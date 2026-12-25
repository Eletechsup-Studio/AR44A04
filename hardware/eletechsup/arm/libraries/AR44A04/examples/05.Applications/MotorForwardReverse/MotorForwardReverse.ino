// 37  MotorForwardReverse | Eletechsup AR44A04
// Simulate forward and reverse with Y1 and Y2.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set deadMs to 2000 for a two-second pause after stopping. Keep count at 1.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long deadMs = 1000;
const byte count = 1;

// APPLICATION LOGIC

Timer dead[count]; 
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Hold X1 or X2 for direction. X3 blocks forward, X4 blocks reverse. A held command can
  // resume after a limit clears.
  for (byte i = 0; i < count; i++) {
    byte a = outputs[2 * i], b = outputs[2 * i + 1];
    bool f = inputRead(inputs[2 * i]), r = inputRead(inputs[2 * i + 1]);
    if ((f && inputRead(X3)) || (r && inputRead(X4))) {
      f = r = false;
    }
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
