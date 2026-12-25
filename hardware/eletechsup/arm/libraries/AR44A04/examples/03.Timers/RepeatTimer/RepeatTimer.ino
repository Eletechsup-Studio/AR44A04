// 21  RepeatTimer | Eletechsup AR44A04
// Run a fixed number of Y1 pulses after pressing X1.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set cycles to 3, onMs to 1000 and offMs to 2000 for three one-second
// pulses. Zero repeats forever.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
// Number of ON pulses per run. A value of zero disables the pulse limit.
const unsigned cycles = 5;
// Set the energized and released portions of each cycle separately.
const unsigned onMs = 2000, offMs = 3000;

// APPLICATION LOGIC

unsigned remaining = cycles;

Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 restarts the count. X2 cancels. The counter decreases at the end of each ON phase.
  if (inputPressed(X1)) {
    remaining = cycles;
    relayOn(Y1);
    t.arm();
  }
  if (inputRead(X2)) {
    t.stop();
    relayOff(Y1);
  }
  // Select the interval for the current phase before switching the output.
  if (t.due(relayRead(Y1) ? onMs : offMs)) {
    if (relayRead(Y1)) {
      relayOff(Y1);
      if (cycles && --remaining == 0) {
        t.stop();
        return;
      }
    } else
      relayOn(Y1);
    t.arm();
  }
}
