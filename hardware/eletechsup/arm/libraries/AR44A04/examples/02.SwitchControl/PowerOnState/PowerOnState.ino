// 16  PowerOnState | Eletechsup AR44A04
// Choose the startup relay pattern, then toggle with X1 to X4.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set initialMask to 5 for Y1 and Y3. Use 0 for all off. Range 0 to 15.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte initialMask = 0;

// APPLICATION LOGIC

void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  setMask(initialMask);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Bit weights for Y1 through Y4 are 1, 2, 4 and 8. A nonzero value energizes outputs at
  // startup.
  setMask(relayMask() ^ AR44A04.pressed);
}
