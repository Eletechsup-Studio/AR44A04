// 43  VentilationControl | Eletechsup AR44A04
// Simulate three cumulative ventilation stages.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Increase debounceMs to 100 for slow contacts. A longer filter also delays
// X4.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 requests Y1, X2 requests Y1 and Y2, X3 requests all three. X4 overrides the
  // requests.
  byte level = inputRead(X3) ? 3 : inputRead(X2) ? 2 : inputRead(X1) ? 1 : 0;
  setMask(inputRead(X4) ? 0 : (1 << level) - 1);
}
