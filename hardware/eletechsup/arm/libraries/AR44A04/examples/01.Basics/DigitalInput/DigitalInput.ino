// 04  DigitalInput | Eletechsup AR44A04
// Read X1 to X4 as a decimal number over RS485.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set reportMs to 2000 to print every two seconds.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long reportMs = 1000;

// APPLICATION LOGIC
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // The bit weights are 1, 2, 4 and 8. X1 plus X3 gives 5.
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(reportMs))
    Serial.println(AR44A04.active);
}
