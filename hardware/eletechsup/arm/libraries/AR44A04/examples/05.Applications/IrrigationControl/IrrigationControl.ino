// 42  IrrigationControl | Eletechsup AR44A04
// Run four irrigation zones in order.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set zoneMs to 60000UL for one minute per zone.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long zoneMs = 10000;

// APPLICATION LOGIC
Timer t;
byte zone = 0;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 starts zone 1. Only one zone runs at a time. X2 cancels the sequence.
  if (inputPressed(X1)) {
    zone = 0;
    t.arm();
  }
  if (inputRead(X2))
    t.stop();
  if (t.due(zoneMs)) {
    zone++;
    if (zone == 4)
      t.stop();
    else
      t.arm();
  }
  setMask(t.running ? 1 << zone : 0);
}
