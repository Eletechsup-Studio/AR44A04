// 38  DualMotorControl | Eletechsup AR44A04
// Simulate two independent direction pairs.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set deadMs to 2000 for both pairs. Keep count at 2.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long deadMs = 1000;
const byte count = 2;

// APPLICATION LOGIC

Timer dead[count];
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 and X2 select Y1 or Y2. X3 and X4 select Y3 or Y4. Both commands together stop
  // that pair.
  for (byte i = 0; i < count; i++) {
    byte a = outputs[2 * i], b = outputs[2 * i + 1];
    bool f = inputRead(inputs[2 * i]), r = inputRead(inputs[2 * i + 1]);
    if ((relayRead(a) && (!f || r)) || (relayRead(b) && (!r || f))) {
      relayOff(a);
      relayOff(b);
      dead[i].arm();
    }
    if (f == r || (dead[i].running && !dead[i].due(deadMs)))
      continue;
    relayOn(f ? a : b);
  }
}
