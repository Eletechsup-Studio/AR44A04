// 48  BatchCounter | Eletechsup AR44A04
// Pulse Y1 at each completed batch of X1 presses.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set batchSize to 10 and pulseMs to 2000 for two seconds every ten counts.
// Use 1 to 255.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte batchSize = 5;
const unsigned long pulseMs = 1000;

// APPLICATION LOGIC
byte count = 0;
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // The count clears automatically. A new batch completed during a pulse extends the
  // output.
  if (inputPressed(X1) && ++count == batchSize) {
    count = 0;
    t.arm();
  }
  if (t.due(pulseMs))
    t.stop();
  relayWrite(Y1, t.running);
}
