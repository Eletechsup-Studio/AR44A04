// 51  ParameterSave | Eletechsup AR44A04
// Choose a pulse length and save it in Flash.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Flash stores one shared record. Saving a different example replaces the previous
// record.
// Customize: Set defaultSeconds to 4 for a blank board. A saved value takes priority.
// Use example 53 to reset it.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned defaultSeconds = 1;

// APPLICATION LOGIC
Timer t;
unsigned seconds;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  seconds = configLoad(51, defaultSeconds);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // X1 advances 1 to 10 seconds. X2 saves. X3 starts Y1. The LED lights on save failure.
  if (inputPressed(X1))
    seconds = seconds % 10 + 1;
  if (inputPressed(X2))
    digitalWrite(LED_BUILTIN, configSave(51, seconds) ? LOW : HIGH);
  if (inputPressed(X3))
    t.arm();
  if (t.due(seconds * 1000UL))
    t.stop();
  relayWrite(Y1, t.running);
}
