// 58  FirmwareInfo | Eletechsup AR44A04
// Return a firmware identification string.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Edit versionText to include your product code, for example AR44A04 Pump
// 1.2.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const char versionText[] = "AR44A04 Example58 Core 0.6.0";

// APPLICATION LOGIC
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Send ASCII ? with no line ending. The reply identifies this sketch and core release.
  if (Serial.read() == '?') {
    delay(2);
    Serial.println(versionText);
  }
}
