// 56  StateMachine | Eletechsup AR44A04
// Run a three-stage state machine after X1.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set ms to {0, 3000, 10000, 5000}. Index 0 represents idle.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned ms[] = {0, 2000, 5000, 3000};

// APPLICATION LOGIC
Timer t;
byte state = 0;

void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Y1 prepares, Y2 runs and Y3 cools down. X2 returns to idle immediately after
  // debounce.
  if (!state && inputPressed(X1)) {
    state = 1;
    t.arm();
  }
  if (inputRead(X2))
    state = 0;
  if (state && t.due(ms[state])) {
    state = (state + 1) % 4;
    t.arm();
  }
  setMask(state ? 1 << (state - 1) : 0);
}
