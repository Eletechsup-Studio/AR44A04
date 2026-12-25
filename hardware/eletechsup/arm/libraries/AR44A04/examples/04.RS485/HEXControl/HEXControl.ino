// 31  HEXControl | Eletechsup AR44A04
// Set all four outputs with a three-byte binary message.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 115200 8N1. Close the serial monitor before uploading.
// Customize: Set gapMs to 100 for a longer inter-byte timeout. Masks must be 00 through
// 0F.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44A04.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long gapMs = 50;

// APPLICATION LOGIC
Timer t;
byte n = 0, mask = 0;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Send A5 03 FC in hex to energize Y1 and Y2. The final byte is the mask XOR FF.
  int c = Serial.read();
  if (t.due(gapMs))
    n = 0;
  if (c < 0)
    return;
  t.arm();
  if (!n) {
    if (c == 0xa5)
      n = 1;
  } else if (n == 1) {
    mask = c;
    n = 2;
  } else {
    if (mask < 16 && (mask ^ c) == 255)
      setMask(mask);
    n = 0;
  }
}
