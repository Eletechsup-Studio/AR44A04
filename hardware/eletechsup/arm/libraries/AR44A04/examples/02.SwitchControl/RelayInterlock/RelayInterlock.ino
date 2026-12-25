// 12  RelayInterlock | Eletechsup AR44A04
// Select one output using the corresponding input.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// Customize: Use debounceMs = 40 for mechanical buttons. This software selector
// provides no physical interlock.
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

  // Press the selected button again to clear it. Multiple new presses in one scan clear
  // all outputs.
  byte m = AR44A04.pressed;
  if (m)
    setMask((m & (m - 1)) || relayMask() == m ? 0 : m);
}
