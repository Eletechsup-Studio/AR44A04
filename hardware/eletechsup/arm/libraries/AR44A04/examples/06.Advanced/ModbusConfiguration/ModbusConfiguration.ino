// 57  ModbusConfiguration | Eletechsup AR44A04
// Set the X1 to Y1 pulse duration using Modbus.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 9600 8N1. To replace this sketch, use automatic upload. For Boot 0.4 recovery hold KEY at power-up for 0.5 s.
// Flash stores one shared record. Saving a different example replaces the previous
// record.
// Customize: Write 5000 for five seconds. Set defaultMs for unsaved boards. Saved
// settings override the default.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44Modbus.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long defaultMs = 1000;
const byte nodeId = 1; // Match the remote station. Range: 1 to 247.

// APPLICATION LOGIC
AR44Modbus bus;
Timer t;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  // Configure the application bus. The bootloader always uses 115200.
  bus.begin();
  bus.parameter = configLoad(57, defaultMs);
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Write FC06 register 0 in milliseconds. X2 saves the value. FC03 reads it. Changing it
  // during a pulse changes the deadline.
  // Process complete RTU frames promptly. Long blocking delays can merge requests.
  bus.poll(nodeId);
  if (inputPressed(X2) && !configSave(57, bus.parameter))
    ledOn();
  if (inputPressed(X1)) {
    relayOn(Y1);
    t.arm();
  }
  if (t.due(bus.parameter)) {
    relayOff(Y1);
    t.stop();
  }
}
