#pragma once
extern "C" int keyInit(void);
extern "C" int keyReleased(void);
extern "C" void rebootBoard(void);
static bool keyEnabled, keyResetPending, keyDark, restoreFault;
static byte ledSteps;
void change(byte mask, byte state, unsigned duration);
// Require a stable release after boot. Holding through reset cannot loop.
// Any observed release cancels a press. Reject long gaps in sampling.
static void serviceKey() {
  static bool armed, pressing;
  static unsigned releasedAt, pressedAt, lastSample;
  if (!keyEnabled || keyResetPending) return;
  unsigned now = millis();
  if (now - lastSample > 50) {
    armed = pressing = false;
    releasedAt = now;
  }
  lastSample = now;
  if (keyReleased()) {
    if (keyDark && !keyResetPending) {
      keyDark = false;
      digitalWrite(LED_BUILTIN, LOW);
    }
    pressing = false;
    if (now - releasedAt >= 30) armed = true;
  } else {
    releasedAt = now;
    if (!armed) return;
    if (!pressing) {
      pressedAt = now;
      pressing = keyDark = true;
      ledSteps = 0; // KEY overrides startup and Modbus flashes.
      digitalWrite(LED_BUILTIN, HIGH);
    }
    if (now - pressedAt >= KEY_HOLD_MS) {
      keyResetPending = true;
      change(15, 0, 0); // Drop all outputs even during a long UART response.
      digitalWrite(LED_BUILTIN, LOW);
      armed = pressing = false;
    }
  }
}


// PA7 is active low. Start with a dark interval so activity is visible
// even when the idle LED is already lit. Never block the RTU polling loop.
static unsigned ledEdge;

static void signalActivity(byte count) {
  if (keyDark || keyResetPending || restoreFault) return;
  // During rapid polling keep the current phase, then finish the configured sequence.
  // Restarting the timer on every packet would freeze the LED.
  if (!ledSteps) {
    digitalWrite(LED_BUILTIN, HIGH);
    ledEdge = millis();
    ledSteps = count * 2 - 1;
  } else {
    byte requested = count * 2 - (ledSteps & 1);
    if (requested > ledSteps) ledSteps = requested; // Never shorten startup.
  }
}
static void serviceLed() {
  if (keyDark || keyResetPending) return;
  if (restoreFault) { digitalWrite(LED_BUILTIN, (millis() / 100u) & 1u); return; }
  if (ledSteps && millis() - ledEdge >= LED_STEP_MS) {
    ledEdge = millis();
    --ledSteps;
    digitalWrite(LED_BUILTIN, (ledSteps & 1) ? HIGH : LOW);
  }
}

extern "C" {
void configureParity(unsigned);
unsigned sendRTU(const byte *, unsigned);
void loadSettings(unsigned short *);
int saveSettings(const unsigned short *);
void rebootBoard();
}
using Reg = unsigned short;
const unsigned rates[] = {1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200};
// Slots 0..15 mirror F0..FF. Slots 16..19 hold input qualification times.
Reg cfg[20], counts[4], subtractBy[4];
void defaults(Reg *p) {
  for (int i = 0; i < 20; i++)
    p[i] = i >= 16 ? WIDTH : 0;
  p[10] = DEFAULT_MODE;
  p[13] = DEFAULT_ID;
  p[14] = DEFAULT_RATE;
  p[15] = DEFAULT_PARITY;
}
byte dout, raw, qualified;
unsigned started[4], remaining[4], sinceOn[4], gap, lastGood, lastTx,
    lastReport, lastRemote;
void change(byte mask, byte state, unsigned duration = 0) {
  dout = (dout & ~mask) | (state & mask);
  for (int i = 0; i < 4; i++)
    if (mask & (1 << i)) {
      remaining[i] = duration;
      sinceOn[i] = millis();
    }
  setMask(dout);
}
void command(int i, Reg v) {
  byte b = 1 << i;
  switch (v >> 8) {
  case 1:
    change(b, b);
    break;
  case 2:
    change(b, 0);
    break;
  case 3:
    change(b, dout ^ b);
    break;
  case 4:
    change(15, b);
    break;
  case 5:
    change(b, b, PULSE_MS);
    break;
  case 6:
    change(b, (v & 255) ? b : 0, 1000u * (v & 255));
    break;
  case 7:
    change(15, 15);
    break;
  case 8:
    change(15, 0);
    break;
  }
}
void serviceIO() {
  AR44A04.update();
  unsigned now = millis();
  for (int i = 0; i < 4; i++) {
    byte b = 1 << i;
    if (remaining[i] && now - sinceOn[i] >= remaining[i])
      change(b, 0);
    // Count each continuous low once. Do not add the button debounce time.
    if (digitalRead(inputs[i])) {
      raw &= ~b;
      qualified &= ~b;
    } else {
      if (!(raw & b)) {
        started[i] = now;
        raw |= b;
      }
      if (!(qualified & b) && now - started[i] >= 10u * cfg[16 + i]) {
        qualified |= b;
        if (counts[i] != 65535)
          counts[i]++;
      }
    }
    if (AR44A04.pressed & b)
      switch (cfg[10]) {
      case 1:
        command(i, 0x300);
        break;
      case 2:
        command(i, 0x400);
        break;
      case 3:
        command(i, 0x500);
        break;
      case 4:
        change(i < 2 ? 3 : 12, b);
        break;
      }
  }
  if (cfg[10] == 5 && dout != AR44A04.active)
    change(15, AR44A04.active);
}
// Keep timers running while the UART drains a long FC03 response.
// Save only from the main loop, never from inside a UART transmission.
// A failed Flash write leaves the board running and requires a new press.
static void applyKeyReset() {
  if (!keyResetPending) return;
  keyResetPending = keyDark = false;
  Reg factory[20];
  defaults(factory);
  for (unsigned i = 0; i < 20; ++i) {
    if (cfg[i] == factory[i]) continue;
    if (!saveSettings(factory)) {
      restoreFault = true; // Keep relays off until retry or power cycle.
      return;
    }
    break;
  }
  delay(300); // Make the success indication visible before reboot.
  rebootBoard();
}
extern "C" void serviceDuringTx(void) {
  serviceKey();
  serviceLed();
  if (!keyResetPending) serviceIO();
}
constexpr unsigned MAX_READ = 125;
byte rx[64], tx[5 + 2 * MAX_READ];
unsigned used, lastByte, pending, due;
bool overflow, restart;
Reg crc(const byte *p, unsigned n) {
  Reg c = 65535;
  while (n--) {
    c ^= *p++;
    for (int j = 0; j < 8; j++)
      c = (c >> 1) ^ ((c & 1) ? 0xa001 : 0);
  }
  return c;
}
Reg get16(unsigned i) { return rx[i] * 256 + rx[i + 1]; }
void put16(unsigned i, Reg v) {
  tx[i] = v >> 8;
  tx[i + 1] = v;
}
void transmit(unsigned n) {
  Reg c = crc(tx, n);
  tx[n] = c;
  tx[n + 1] = c >> 8;
  sendRTU(tx, n + 2);
  lastTx = micros();
}
bool special(unsigned a) {
  return a == 0xf3 || a == 0xf5 || a == 0xf6 || a == 0xf8 ||
         (a >= 0xfa && a <= 0xff);
}
int readReg(unsigned a) {
  if (a < 4)
    return (dout >> a) & 1;
  if (a >= 32 && a < 36)
    return counts[a - 32];
  if (a >= 64 && a < 68)
    return subtractBy[a - 64];
  if (a >= 96 && a < 100)
    return cfg[a - 80];
  if (a == 128)
    return dout;
  if (a == 144)
    return AR44A04.active;
  return special(a) ? cfg[a - 240] : 0;
}
// Validate the whole FC10 transaction before changing any relay or counter.
// Return a Modbus exception number on failure.
int writeRegs(unsigned a, unsigned n, unsigned offset) {
  Reg next[20];
  for (int i = 0; i < 20; i++)
    next[i] = cfg[i];
  bool reset = false;
  for (unsigned k = 0; k < n; k++) {
    unsigned r = a + k, v = get16(offset + 2 * k);
    if (r < 4) {
      if (v < 256 || v > 2048 || ((v & 255) && (v >> 8) != 6))
        return 3;
    } else if (r >= 64 && r < 68)
      continue;
    else if (r >= 96 && r < 100) {
      if (v > 199)
        return 3;
      next[r - 80] = v;
    } else if (r == 128) {
      if (v > 15)
        return 3;
    } else if (special(r)) {
      switch (r) {
      case 0xf5:
      case 0xf8:
        if (v > 255)
          return 3;
        break;
      case 0xf6:
        if (v > 1)
          return 3;
        break;
      case 0xfa:
        if (v > 5)
          v = 0;
        break;
      case 0xfb:
        if (v || n != 1)
          return 3;
        reset = true;
        break;
      case 0xfc:
        if (v > 25)
          v = 0;
        break;
      case 0xfd:
        if (!v || v > 247)
          return 3;
        break;
      case 0xfe:
        if (v > 7) {
          if (n != 1)
            return 3;
          reset = true;
        }
        break;
      case 0xff:
        if (v > 2)
          return 3;
        break;
      }
      next[r - 240] = v;
    } else
      return 2;
  }
  if (reset)
    defaults(next);
  for (int i = 0; i < 20; i++)
    if (next[i] != cfg[i]) {
      if (!saveSettings(next))
        return 4;
      for (int j = 0; j < 20; j++)
        cfg[j] = next[j];
      lastRemote = lastReport = millis();
      break;
    }
  restart = reset;
  for (unsigned k = 0; k < n; k++) {
    unsigned r = a + k, v = get16(offset + 2 * k);
    if (r < 4)
      command(r, v);
    if (r >= 64 && r < 68) {
      int i = r - 64;
      subtractBy[i] = v;
      counts[i] = counts[i] > v ? counts[i] - v : 0;
    }
    if (r == 128)
      change(15, v);
  }
  return 0;
}
int execute(byte f, unsigned a, unsigned v, unsigned &len) {
  len = 6;
  if (f == 1 || f == 2 || f == 15) {
    if (!v || v > 4)
      return 3;
    if (a + v > 4)
      return 2;
    byte mask = (1 << v) - 1;
    if (f == 15) {
      if (rx[6] != 1)
        return 3;
      change(mask << a, rx[7] << a);
    } else {
      tx[2] = 1;
      tx[3] = ((f == 1 ? dout : AR44A04.active) >> a) & mask;
      len = 4;
    }
  } else if (f == 5) {
    if (a > 3)
      return 2;
    if (v != 0 && v != 0xff00)
      return 3;
    change(1 << a, v ? 15 : 0);
  } else if (f == 3) {
    if (!v || v > MAX_READ)
      return 3;
    if (a + v > 256u)
      return 2;
    // Reserved offsets read as zero. Write permissions are unchanged.
    for (unsigned i = 0; i < v; i++)
      put16(3 + 2 * i, readReg(a + i));
    tx[2] = 2 * v;
    len = 3 + 2 * v;
  } else if (f == 6)
    return writeRegs(a, 1, 4);
  else if (f == 16) {
    if (!v || v * 2 != rx[6])
      return 3;
    return writeRegs(a, v, 7);
  } else
    return 1;
  return 0;
}
void process() {
  if (used < 8 || crc(rx, used))
    return;
  byte id = rx[0], f = rx[1];
  unsigned a = get16(2), v = get16(4), len;
  if (used != ((f == 15 || f == 16) ? 9u + rx[6] : 8u))
    return;
  if (id == 255) {
    if (!((f == 3 && a == 253 && v == 1) || (f == 6 && (a == 253 || a == 251))))
      return;
  } else if (id == 0) {
    if (f != 5 && f != 6 && f != 15 && f != 16)
      return;
  } else if (id != cfg[13])
    return;
  for (int i = 0; i < 6; i++)
    tx[i] = rx[i];
  unsigned wait = cfg[12] * 40u;
  int err = execute(f, a, v, len);
  if (err) {
    tx[1] |= 128;
    tx[2] = err;
    len = 3;
  } else {
    lastGood = millis();
    signalActivity(LED_COMMAND_COUNT);
  }
  if (id && !(cfg[6] && a == 128 && (f == 6 || f == 16))) {
    pending = len;
    due = millis() + wait;
  }
}
// Wait for RTU silence. Delayed replies do not block pulse timers.
void pollBus() {
  while (Serial.available()) {
    int c = Serial.read();
    if (c < 0)
      break;
    if (used < sizeof rx)
      rx[used++] = c;
    else
      overflow = true;
    lastByte = micros();
  }
  unsigned now = millis();
  if (cfg[3] && now - lastGood >= 1000u * cfg[3] && !restart)
    rebootBoard();
  if (micros() - lastByte < gap || micros() - lastTx < gap)
    return;
  if (used) {
    if (!overflow && !pending)
      process();
    used = 0;
    overflow = false;
    return;
  }
  if (pending) {
    if ((int)(now - due) < 0)
      return;
    transmit(pending);
    pending = 0;
  } else if (!restart) {
    tx[0] = cfg[13];
    if (cfg[5] && now - lastRemote >= 200u * cfg[5]) {
      lastRemote = now;
      tx[1] = 16;
      put16(2, 128);
      put16(4, 1);
      tx[6] = 2;
      put16(7, AR44A04.active);
      transmit(9);
    } else if (cfg[8] && now - lastReport >= 1000u * cfg[8]) {
      lastReport = now;
      tx[1] = 3;
      tx[2] = 2;
      put16(3, AR44A04.active);
      transmit(5);
    }
  }
  if (restart)
    rebootBoard();
}
