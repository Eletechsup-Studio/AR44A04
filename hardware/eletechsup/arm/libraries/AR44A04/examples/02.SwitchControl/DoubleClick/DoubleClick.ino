// 14  DoubleClick | Eletechsup AR44A04
// Distinguish a single press from a double press on X1.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set windowMs to 500 for slower double clicks. Single clicks then take
// longer to resolve.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long windowMs = 350;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // A second press before the window expires toggles Y2. Otherwise the first press
  // toggles Y1 after the window.
  if (t.due(windowMs)) {
    relayToggle(Y1);
    t.stop();
  }
  if (inputPressed(X1)) {
    if (t.running) {
      relayToggle(Y2);
      t.stop();
    } else
      t.arm();
  }
}
