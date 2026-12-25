// 50  FaultLatch | Eletechsup AR44A04
// Latch X1 to X3 faults and drive Y4 as a summary.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set debounceMs to 30 for a longer stable-input requirement.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.

// APPLICATION LOGIC
byte faults = 0;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Clear all faults, release X4 and press it again to acknowledge. Y4 stays active until
  // acknowledged.
  faults |= AR44A04.active & 7;
  if (inputPressed(X4) && !(AR44A04.active & 7))
    faults = 0;
  setMask(faults ? faults | 8 : 0);
}
