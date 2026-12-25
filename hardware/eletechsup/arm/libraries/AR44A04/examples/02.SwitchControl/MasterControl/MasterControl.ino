// 11  MasterControl | Eletechsup AR44A04
// Use X1 and X2 for individual control, X3 for all on and X4 for all off.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Set allOnPin to X4 and allOffPin to X3 to swap the group buttons.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte allOnPin = X3;
const byte allOffPin = X4;

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // The last check gives X4 priority. X3 operates on a press, not continuously.
  if (inputPressed(X1))
    relayToggle(Y1);
  if (inputPressed(X2))
    relayToggle(Y2);
  if (inputPressed(allOnPin))
    relayAllOn();
  if (inputRead(allOffPin))
    relayAllOff();
}
