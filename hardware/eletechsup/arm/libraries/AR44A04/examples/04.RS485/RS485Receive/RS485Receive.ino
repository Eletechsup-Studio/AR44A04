// 28  RS485Receive | Eletechsup AR44A04
// Control the onboard LED with ASCII digits.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set onChar to 'H' and offChar to 'L' for letter commands.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte onChar = '1';
const byte offChar = '0';

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Send 1 to turn it on or 0 to turn it off. Other bytes are ignored.
  int c = Serial.read();
  if (c == onChar)
    ledOn();
  if (c == offChar)
    ledOff();
}
