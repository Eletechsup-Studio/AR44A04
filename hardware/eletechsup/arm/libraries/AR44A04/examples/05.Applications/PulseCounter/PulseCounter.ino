// 47  PulseCounter | Eletechsup AR44A04
// Count slow pulses on X1 and latch Y1 at the target.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set targetCount to 25 for 25 pulses. Use 1 to 255 with the byte counter.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte targetCount = 10;

// APPLICATION LOGIC
byte count = 0;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X2 resets the count and output. Keep both pulse states longer than the debounce
  // interval.
  if (inputPressed(X1) && count < targetCount)
    count++;
  if (inputRead(X2))
    count = 0;
  relayWrite(Y1, count >= targetCount);
}
