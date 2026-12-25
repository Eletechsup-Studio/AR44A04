// 49  TrafficLight | Eletechsup AR44A04
// Demonstrate a repeating red, green and yellow sequence.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Change ms to {8000, 6000, 2000} for 8 seconds red, 6 green and 2 yellow.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned ms[] = {5000, 4000, 1500};

// APPLICATION LOGIC
Timer t;
byte phase = 0;

void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  t.arm();
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Y1 starts automatically. Each stage replaces the previous stage. Use indicators only.
  if (t.due(ms[phase])) {
    phase = (phase + 1) % 3;
    t.arm();
  }
  setMask(1 << phase);
}
