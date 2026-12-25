// 05  InputFollow | Eletechsup AR44A04
// Make Y1 to Y4 follow X1 to X4 independently.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set enabledMask to 3 to allow only Y1 and Y2. Use 15 for all four.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte enabledMask = 15;

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // The input bitmap drives all four outputs. X2 and X4 together energize Y2 and Y4.
  setMask(AR44A04.active & enabledMask);
}
