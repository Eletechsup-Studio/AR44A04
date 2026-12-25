// 07  InputDebounce | Eletechsup AR44A04
// Report stable X1 transitions over RS485.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Increase debounceMs from 20 to 50 for a noisy switch. Shorter pulses can
// be missed.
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

  // Each press prints ON once. A release prints OFF once, even if the contact bounces.
  if (inputPressed(X1))
    Serial.println("ON");
  if (inputReleased(X1))
    Serial.println("OFF");
}
