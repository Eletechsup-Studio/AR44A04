// 35  RemoteIO | Eletechsup AR44A04
// Mirror a remote board's inputs on the local outputs.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 9600 8N1. To replace this sketch, use automatic upload. For Boot 0.4 recovery hold KEY at power-up for 0.5 s.
// Customize: Set nodeId to the remote address. Keep timeoutMs several times longer than
// pollMs.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44Modbus.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const unsigned long timeoutMs = 1500;
const unsigned long pollMs = 300;
const byte nodeId = 1; // Match the remote station. Range: 1 to 247.

// APPLICATION LOGIC
AR44Modbus bus;
Timer t, alive;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  // Configure the application bus. The bootloader always uses 115200.
  bus.begin();
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Run example 33 on the other board. Lost replies release all local relays after the
  // timeout.
  // A negative result means that no valid reply is available yet.
  int v = bus.readInputs(nodeId);
  if (v >= 0) {
    setMask(v);
    alive.arm();
  }
  // A valid reply restarts the timeout, even when every remote input is off.
  if (alive.due(timeoutMs)) {
    relayAllOff();
    ledOff();
  }
  // Check elapsed time without blocking input scans or serial interrupts.
  if (t.every(pollMs))
    bus.requestInputs(nodeId);
}
