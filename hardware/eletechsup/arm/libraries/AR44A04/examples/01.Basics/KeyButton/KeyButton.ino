// 61 - KEY button on PC0. Requires Core 0.6.1 and a GPIO-configured board.
// A legacy RESET board will still reset on a press. Installing this sketch
// cannot change option bytes. Check the board revision before testing.
// The button shorts PC0 to ground. Keep KEY as an input, never an output.
// Press to light the LED and release to turn it off. Relays remain off.
// This example does not erase settings, even if held longer than 5 seconds.
#include <AR44A04.h>

// Increase to 40 ms for a noisy switch or reduce to 10 ms for faster response.
constexpr unsigned long debounceMs = 25;
static bool lastSample = false;
static bool pressed = false;
static unsigned long changedAt = 0;

void setup() {
  AR44A04.begin();
  pinMode(KEY, INPUT_PULLUP);
  digitalWrite(LED_BUILTIN, HIGH); // The onboard LED is active low.
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  const unsigned long now = millis();
  const bool sample = digitalRead(KEY) == LOW;
  if (sample != lastSample) {
    lastSample = sample;
    changedAt = now;
  }
  // Unsigned subtraction keeps this filter working across millis() rollover.
  if (sample != pressed && now - changedAt >= debounceMs) {
    pressed = sample;
    digitalWrite(LED_BUILTIN, pressed ? LOW : HIGH);
  }
}
