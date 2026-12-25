// 15  MultiInputLogic | Eletechsup AR44A04
// Compare X1 and X2 using three logic functions.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set firstPin to X3 and secondPin to X4 to change the input pair.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte firstPin = X1;
const byte secondPin = X2;

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Y1 is AND, Y2 is OR and Y3 is XOR. With both active expect Y1 and Y2 only.
  bool a = inputRead(firstPin), b = inputRead(secondPin);
  relayWrite(Y1, a && b);
  relayWrite(Y2, a || b);
  relayWrite(Y3, a != b);
}
