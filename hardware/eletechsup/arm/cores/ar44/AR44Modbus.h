#pragma once
#include "AR44A04.h"
// RTU subset, 9600 8N1. Call poll() continuously. One pending request.
class AR44Modbus {
  byte buf[64];
  unsigned n = 0;
  unsigned long last = 0;
  bool overflow = false;
  static uint16_t crc(const byte *b, unsigned size) {
    uint16_t v = 65535;
    while (size--) {
      v ^= *b++;
      for (int i = 0; i < 8; i++)
        v = (v >> 1) ^ ((v & 1) ? 0xa001 : 0);
    }
    return v;
  }
  void send(unsigned size) {
    uint16_t v = crc(buf, size);
    buf[size] = v;
    buf[size + 1] = v >> 8;
    Serial.write(buf, size + 2);
  }
  unsigned receive() {
    while (Serial.available()) {
      int ch = Serial.read();
      if (n < sizeof buf)
        buf[n++] = ch;
      else
        overflow = true;
      last = micros();
    }
    if (!n || micros() - last < 4000)
      return 0;
    unsigned count = n;
    n = 0;
    if (overflow) {
      overflow = false;
      return 0;
    }
    return count >= 5 && !crc(buf, count) ? count : 0;
  }
  uint16_t field(int i) { return (buf[i] << 8) | buf[i + 1]; }
  void error(byte e) {
    buf[1] |= 128;
    buf[2] = e;
    send(3);
  }

public:
  uint16_t parameter = 1000;
  bool changed = false;
  void begin() { Serial.begin(9600); }
  void poll(byte id = 1) {
    unsigned size = receive();
    if (!size || buf[0] != id)
      return;
    byte fn = buf[1];
    if (fn != 1 && fn != 2 && fn != 3 && fn != 5 && fn != 6) {
      error(1);
      return;
    }
    if (size != 8) {
      error(3);
      return;
    }
    unsigned a = field(2), v = field(4);
    if (fn == 1 || fn == 2) {
      if (!v || v > 4) {
        error(3);
        return;
      }
      if (a + v > 4) {
        error(2);
        return;
      }
      buf[2] = 1;
      buf[3] = ((fn == 1 ? relayMask() : AR44A04.active) >> a) & ((1 << v) - 1);
      send(4);
    } else if (fn == 5) {
      if (a >= 4) {
        error(2);
        return;
      }
      if (v != 0 && v != 0xff00) {
        error(3);
        return;
      }
      relayWrite(outputs[a], v != 0);
      send(6);
    } else if (a != 0) {
      error(2);
    } else if (fn == 3) {
      if (v != 1) {
        error(3);
        return;
      }
      buf[2] = 2;
      buf[3] = parameter >> 8;
      buf[4] = parameter;
      send(5);
    } else {
      parameter = v;
      changed = true;
      send(6);
    }
  }
  void requestInputs(byte id = 1) {
    buf[0] = id;
    buf[1] = 2;
    buf[2] = buf[3] = buf[4] = 0;
    buf[5] = 4;
    send(6);
  }
  int readInputs(byte id = 1) {
    if (receive() == 6 && buf[0] == id && buf[1] == 2 && buf[2] == 1)
      return buf[3] & 15;
    return -1;
  }
};
