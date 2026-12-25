// 52  RelayMemory | Eletechsup AR44A04
// Restore the last saved relay bitmap at startup.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Flash stores one shared record. Saving a different example replaces the previous
// record.
// Customize: Set saveMs to 10000 to wait ten seconds. Allow this interval before
// removing power.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long saveMs = 5000;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  setMask(configLoad(52, 0) & 15);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 to X4 toggle outputs. After the last change the sketch waits before saving.
  // Restored relays may energize immediately.
  if (AR44A04.pressed) {
    setMask(relayMask() ^ AR44A04.pressed);
    t.arm();
  }
  if (t.due(saveMs)) {
    if (!configSave(52, relayMask()))
      ledOn();
    t.stop();
  }
}
