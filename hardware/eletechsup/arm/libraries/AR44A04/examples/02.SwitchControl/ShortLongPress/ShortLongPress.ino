// 13  ShortLongPress | Eletechsup AR44A04
// Use one button for two actions.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set longPressMs to 2000 for a two-second hold.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long longPressMs = 1000;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Release X1 before the threshold to toggle Y1. Release at or after it to toggle Y2.
  if (inputPressed(X1))
    t.arm();
  if (inputReleased(X1))
    relayToggle(t.due(longPressMs) ? Y2 : Y1);
}
