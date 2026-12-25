// 29  RS485Echo | Eletechsup AR44A04
// Echo a short binary message after a quiet interval.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set quietMs to 10 for senders with longer gaps between bytes.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned quietMs = 5;

// APPLICATION LOGIC
byte buf[128];
unsigned n = 0;
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Send one request at a time, at most 128 bytes. Wait for the echo before sending
  // another.
  while (Serial.available() && n < 128) {
    buf[n++] = Serial.read();
    t.arm();
  }
  if (t.due(quietMs)) {
    Serial.write(buf, n);
    n = 0;
    t.stop();
  }
}
