// 55  MultiTask | Eletechsup AR44A04
// Run a heartbeat, a toggle switch and a pulse concurrently.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set pulseMs to 5000 and halfPeriodMs to 250 to change the two timers
// independently.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long halfPeriodMs = 500;
const unsigned long pulseMs = 3000;

// APPLICATION LOGIC
Timer t, pulse;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 toggles Y1. X2 starts or extends a Y2 pulse. Both stay responsive while the LED
  // blinks.
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(halfPeriodMs))
    ledToggle();
  if (inputPressed(X1))
    relayToggle(Y1);
  if (inputPressed(X2))
    pulse.arm();
  if (pulse.due(pulseMs))
    pulse.stop();
  relayWrite(Y2, pulse.running);
}
