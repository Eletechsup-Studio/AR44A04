// 30  ASCIIControl | Eletechsup AR44A04
// Control four relays with ASCII letters.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set clearChar to '!' to change the all-off command.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte clearChar = '0';

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // A through D turn on Y1 through Y4. Lowercase letters turn them off. Send 0 to clear
  // all.
  int c = Serial.read();
  if (c >= 'A' && c <= 'D')
    relayOn(outputs[c - 'A']);
  if (c >= 'a' && c <= 'd')
    relayOff(outputs[c - 'a']);
  if (c == clearChar)
    relayAllOff();
}
