// 60  AI_Template | Eletechsup AR44A04
// Start a custom sketch with a heartbeat and stop override.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set halfPeriodMs to 250. Add new actions before the X4 check to preserve
// stop priority.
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

  // X1 toggles Y1 and X4 clears all outputs. Keep update at the start of every loop.
  
  if (inputPressed(X1))
    relayToggle(Y1);
  // Apply the global stop last so it overrides simultaneous commands.
  if (inputRead(X4))
    relayAllOff();
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(halfPeriodMs))
    ledToggle();
}
