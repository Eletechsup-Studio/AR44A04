// 59  HardwareTest | Eletechsup AR44A04
// Check the four inputs, relay commands and LED together.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set halfPeriodMs to 1000 to slow the LED heartbeat without changing input
// scanning.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long halfPeriodMs = 500;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Send ASCII ? to read DI and DO. With only X3 active expect DI=4 DO=4. DO reads the
  // output pin, not the relay contacts.
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(halfPeriodMs))
    ledToggle();
  setMask(AR44A04.active);
  if (Serial.read() == '?') {
    delay(2);
    Serial.print("DI=");
    Serial.print(AR44A04.active);
    Serial.print(" DO=");
    Serial.println(relayMask());
  }
}
