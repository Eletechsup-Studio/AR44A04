// 40  DrainageControl | Eletechsup AR44A04
// Simulate draining with Y1.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set maxRunMs to 90000UL for a 90-second maximum.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long maxRunMs = 60000;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // A new X2 high-level request starts draining. X1 low level, X3 fault or timeout stops
  // it.
  if (inputPressed(X2))
    t.arm();
  if (inputRead(X1) || inputRead(X3) || t.due(maxRunMs))
    t.stop();
  relayWrite(Y1, t.running);
}
