// 08  NonBlocking | Eletechsup AR44A04
// Run a heartbeat while four outputs follow their inputs.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Change halfPeriodMs to 1000 for a two-second LED cycle.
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

  // The timer checks elapsed time without delaying the next input scan.
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(halfPeriodMs))
    ledToggle();
  setMask(AR44A04.active);
}
