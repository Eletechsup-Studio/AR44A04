// Eletechsup(RS485 AR44A04) - Modbus RTU factory application
// Select Eletechsup(RS485 AR44A04). Disconnect relay loads before upload.
// To change defaults edit these constants, upload, then restore defaults via
// FF 06 00 FB 00 00 ED E5 at the CURRENT line settings (one board only).
// Existing Flash settings take precedence until restored.
#include <AR44A04.h>
constexpr unsigned DEFAULT_ID = 1; // 1..247
constexpr unsigned DEFAULT_RATE =
    3; // 0..7: 1200/2400/4800/9600/19200/38400/57600/115200
constexpr unsigned DEFAULT_PARITY = 0; // 0 none, 1 even, 2 odd
constexpr unsigned DEFAULT_MODE =
    0; // 0 independent, 1 toggle, 2 exclusive, 3 pulse, 4 pairs, 5 follow
constexpr unsigned WIDTH = 10; // 0..199 in 10 ms units; independent of debounce
constexpr unsigned DEBOUNCE_MS = 20, PULSE_MS = 500;

// Status LED (PA7, active LOW). Re-upload after editing these settings.
// Changes take effect on startup without restoring Modbus defaults.
constexpr unsigned LED_STEP_MS = 70;   // Duration of each OFF or ON phase in ms
constexpr unsigned LED_BOOT_COUNT = 5; // Application startup
constexpr unsigned LED_COMMAND_COUNT = 3; // Accepted Modbus request
static_assert(LED_BOOT_COUNT >= 1 && LED_BOOT_COUNT <= 127 &&
              LED_COMMAND_COUNT >= 1 && LED_COMMAND_COUNT <= 127 && LED_STEP_MS >= 1,
              "Invalid LED settings");

static_assert(DEFAULT_ID >= 1 && DEFAULT_ID <= 247 && DEFAULT_RATE <= 7 &&
                  DEFAULT_PARITY <= 2 && DEFAULT_MODE <= 5 && WIDTH <= 199,
              "Invalid factory settings");
constexpr unsigned KEY_HOLD_MS = 5000; // Hold KEY to restore the factory settings and reboot
#include "rtu.h"
void setup() {
  AR44A04.begin(DEBOUNCE_MS);
  keyEnabled = keyInit();
  defaults(cfg);
  loadSettings(cfg);
  unsigned baud = rates[cfg[14]];
  Serial.begin(baud);
  configureParity(cfg[15]);
  gap =
      baud > 19200 ? 1750 : (3500000UL * (cfg[15] ? 11 : 10) + baud - 1) / baud;
  lastGood = millis();
  digitalWrite(LED_BUILTIN, HIGH);
  pinMode(LED_BUILTIN, OUTPUT);
  signalActivity(LED_BOOT_COUNT);
}
void loop() {
  serviceKey();
  applyKeyReset();
  if (restoreFault) { serviceLed(); return; }
  serviceIO();
  pollBus();
  serviceLed();
}
