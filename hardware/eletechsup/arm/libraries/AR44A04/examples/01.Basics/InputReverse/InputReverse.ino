// 06  InputReverse | Eletechsup AR44A04
// Invert X1 on Y1 after startup.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set startupMs to 1000 for a one-second guard. Keep it longer than
// debounceMs.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long startupMs = 100;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  t.arm();
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // With X1 inactive, Y1 energizes automatically after the startup delay. Hold X1 active
  // to keep Y1 off.
  if (t.due(startupMs))
    relayWrite(Y1, !inputRead(X1));
}
