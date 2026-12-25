// 41  AlternatePump | Eletechsup AR44A04
// Alternate Y1 and Y2 on successive X1 requests.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set transferMs to 3000 for a three-second start and transfer delay.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long transferMs = 1000;

// APPLICATION LOGIC
byte chosen = 1;
Timer wait;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X2 and X3 mark the respective pump unavailable. X4 inhibits both. A held request can
  // resume when the inhibit clears.
  if (inputPressed(X1)) {
    chosen ^= 1;
    wait.arm();
  }
  if (!inputRead(X1) || inputRead(X4)) {
    relayAllOff();
    return;
  }
  bool bad[] = {inputRead(X2), inputRead(X3)};
  if (bad[chosen]) {
    relayAllOff();
    if (!bad[chosen ^ 1]) {
      chosen ^= 1;
      wait.arm();
    }
    return;
  }
  if (wait.due(transferMs))
    setMask(1 << chosen);
}
