// 18  OffDelay | Eletechsup AR44A04
// Hold Y1 on after X1 releases.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set duration to 5000 to keep Y1 on for five seconds after release.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
// Timer interval in milliseconds. Use 10000UL for ten seconds.
const unsigned long duration = 3000;

// APPLICATION LOGIC

Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 turns Y1 on immediately. Each release starts a fresh hold period.
  if (inputReleased(X1))
    t.arm();
  relayWrite(Y1, inputRead(X1) || (t.running && !t.due(duration)));
}
