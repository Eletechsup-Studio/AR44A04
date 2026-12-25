// 03  RelaySequence | Eletechsup AR44A04
// Press X1 to start rotating through Y1 to Y4. Hold X2 to stop.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set stepMs to 5000 for five seconds per relay.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long stepMs = 2000;

// APPLICATION LOGIC
Timer t;
byte i = 0;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // One relay runs at a time. The sequence wraps from Y4 to Y1.
  if (inputPressed(X1)) {
    i = 0;
    t.arm();
  }
  if (inputRead(X2))
    t.stop();
  if (t.due(stepMs)) {
    i = (i + 1) % 4;
    t.arm();
  }
  setMask(t.running ? 1 << i : 0);
}
