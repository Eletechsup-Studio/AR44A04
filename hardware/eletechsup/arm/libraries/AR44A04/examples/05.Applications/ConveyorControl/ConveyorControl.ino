// 46  ConveyorControl | Eletechsup AR44A04
// Simulate a conveyor startup from Y4 back to Y1.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Use lamps for simulation. Real machines need independent stop circuits, interlocks
// and load protection.
// Customize: Set stepMs to 5000 for five seconds between stages.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long stepMs = 3000UL;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 starts the sequence. X2 stop or X3 fault cancels it. Each running stage stays on.
  if (inputPressed(X1))
    t.arm();
  if (inputRead(X2) || inputRead(X3))
    t.stop();
  for (byte i = 0; i < 4; i++)
    relayWrite(outputs[3 - i], t.due(stepMs * i));
}
