#pragma once
#include <Arduino.h>
const byte inputs[] = {X1, X2, X3, X4}, outputs[] = {Y1, Y2, Y3, Y4};
class ARBoard {
public:
  byte active = 0, pressed = 0, released = 0;
  void begin(unsigned debounce = 20) {
    interval = debounce;
    active = pressed = released = raw = 0;
    for (byte i = 0; i < 4; i++) {
      pinMode(inputs[i], INPUT_PULLUP);
      digitalWrite(outputs[i], LOW);
      pinMode(outputs[i], OUTPUT);
    }
  }
  void update() {
    unsigned long now = millis();
    pressed = released = 0;
    for (byte i = 0; i < 4; i++) {
      byte bit = 1 << i;
      bool state = !digitalRead(inputs[i]);
      if (state != bool(raw & bit)) {
        raw ^= bit;
        changed[i] = now;
      }
      if (((raw ^ active) & bit) && now - changed[i] >= interval) {
        active ^= bit;
        if (state)
          pressed |= bit;
        else
          released |= bit;
      }
    }
  }

private:
  byte raw = 0;
  unsigned interval = 20;
  unsigned long changed[4] = {};
};
extern ARBoard AR44A04;
inline byte inputBit(byte x) {
  for (byte i = 0; i < 4; i++)
    if (inputs[i] == x)
      return 1 << i;
  return 0;
}
inline bool inputRead(byte x) { return AR44A04.active & inputBit(x); }
inline bool inputPressed(byte x) { return AR44A04.pressed & inputBit(x); }
inline bool inputReleased(byte x) { return AR44A04.released & inputBit(x); }
inline void relayWrite(byte y, bool on) { digitalWrite(y, on); }
inline bool relayRead(byte y) { return digitalRead(y); }
inline void relayOn(byte y) { relayWrite(y, true); }
inline void relayOff(byte y) { relayWrite(y, false); }
inline void relayToggle(byte y) { relayWrite(y, !relayRead(y)); }
inline byte relayMask() {
  byte result = 0;
  for (byte i = 0; i < 4; i++)
    if (relayRead(outputs[i]))
      result |= 1 << i;
  return result;
}
inline void setMask(byte m) {
  for (byte i = 0; i < 4; i++)
    if (!(m & (1 << i)))
      relayOff(outputs[i]);
  for (byte i = 0; i < 4; i++)
    if (m & (1 << i))
      relayOn(outputs[i]);
}
inline void relayAllOff() { setMask(0); }
inline void relayAllOn() { setMask(15); }
inline void ledOn() { digitalWrite(LED_BUILTIN, LOW); }
inline void ledOff() { digitalWrite(LED_BUILTIN, HIGH); }
inline void ledToggle() {
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}
struct Timer {
  unsigned long start = 0;
  bool running = false;
  void arm() {
    start = millis();
    running = true;
  }
  void stop() { running = false; }
  bool due(unsigned long ms) { return running && millis() - start >= ms; }
  bool every(unsigned long ms) {
    if (!running)
      arm();
    if (!due(ms))
      return false;
    arm();
    return true;
  }
};
extern "C" {
bool configSave(uint32_t key, uint32_t value);
uint32_t configLoad(uint32_t key, uint32_t fallback);
void watchdogStart(void);
void watchdogFeed(void);
}
