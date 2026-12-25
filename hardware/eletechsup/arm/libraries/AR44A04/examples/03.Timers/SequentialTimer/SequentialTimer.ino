// 24  SequentialTimer | Eletechsup AR44A04
// Start four outputs in order using X1. X2 stops all.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set stepMs to 5000 for starts at 0, 5, 10 and 15 seconds.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long stepMs = 2000UL;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Y1 starts immediately. Earlier outputs stay on as each new stage starts.
  if (inputPressed(X1))
    t.arm();
  if (inputRead(X2))
    t.stop();
  for (byte i = 0; i < 4; i++)
    relayWrite(outputs[i], t.due(i * stepMs));
}
