// 25  IndependentTimers | Eletechsup AR44A04
// Use four independent retriggerable pulse timers.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Edit ms in channel order. Use {1000, 5000, 3000, 4000} to change only Y2
// to five seconds.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned ms[] = {1000, 2000, 3000, 4000};

// APPLICATION LOGIC
Timer t[4];

void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 to X4 restart only their matching timers. Multiple timers can run together.
  for (byte i = 0; i < 4; i++) {
    if (inputPressed(inputs[i]))
      t[i].arm();
    // Only this channel expires. The other three timers keep running.
    if (t[i].due(ms[i]))
      t[i].stop();
    relayWrite(outputs[i], t[i].running);
  }
}
