// 54  Watchdog | Eletechsup AR44A04
// Exercise the independent watchdog.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set halfPeriodMs to 250 for a faster heartbeat. The watchdog timeout is
// set separately in storage.c.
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
  watchdogStart();
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Hold X1 to stop feeding it. The board resets after about a second. Release X1 to
  // avoid repeated resets.
  if (!inputRead(X1))
    watchdogFeed();
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(halfPeriodMs))
    ledToggle();
}
