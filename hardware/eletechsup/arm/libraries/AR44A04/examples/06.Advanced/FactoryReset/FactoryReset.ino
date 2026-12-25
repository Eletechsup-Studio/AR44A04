// 53  FactoryReset | Eletechsup AR44A04
// Reset the saved pulse length used by example 51.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Flash stores one shared record. Saving a different example replaces the previous
// record.
// Customize: Set resetSeconds to 3 to restore three seconds. Keep it between 1 and 10.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long holdMs = 3000;
const unsigned resetSeconds = 1;

// APPLICATION LOGIC
Timer hold, t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Hold X4 for three seconds. The LED lights after a successful save. Press X1 to test
  // the restored interval.
  if (inputPressed(X4))
    hold.arm();
  if (inputReleased(X4))
    hold.stop();
  if (hold.due(holdMs)) {
    if (configSave(51, resetSeconds))
      ledOn();
    hold.stop();
  }
  if (inputPressed(X1))
    t.arm();
  if (t.due(configLoad(51, resetSeconds) * 1000UL))
    t.stop();
  relayWrite(Y1, t.running);
}
