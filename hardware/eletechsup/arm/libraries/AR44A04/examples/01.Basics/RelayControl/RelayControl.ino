// 02  RelayControl | Eletechsup AR44A04
// Drive Y1 while X1 is active.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Change sourcePin to X2 and targetPin to Y3 to control Y3 from X2.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte sourcePin = X1;
const byte targetPin = Y1;

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // A maintained input keeps the relay energized. Releasing it turns the relay off.
  relayWrite(targetPin, inputRead(sourcePin));
}
