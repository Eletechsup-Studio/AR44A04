// 10  StartStop | Eletechsup AR44A04
// Latch Y1 with X1 and stop it with X2.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set startPin to X3 and stopPin to X4 to move both controls.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte startPin = X1;
const byte stopPin = X2;

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Stop has priority if both are active. Release and press Start again to restart.
  if (inputPressed(startPin))
    relayOn(Y1);
  if (inputRead(stopPin))
    relayOff(Y1);
}
