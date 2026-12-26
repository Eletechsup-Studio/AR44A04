// 33  ModbusRTUSlave | Eletechsup AR44A04
// Serve four coils and four discrete inputs on one RS485 node.
// X1-X4 are active low. The library converts an active input to true. Y1-Y4 energize on
// HIGH. Disconnect loads for the first test.
// RS485: 9600 8N1. To replace this sketch, use automatic upload. For Boot 0.4 recovery hold KEY at power-up for 0.5 s.
// Customize: Set nodeId to 7 and address the node as 7 in the master. Valid IDs are 1
// to 247.
// Save a copy, edit the settings below, then click Verify and Upload. Time values use
// milliseconds (1000 ms = 1 second), unless labeled in seconds.

#include <AR44Modbus.h>

// USER SETTINGS
// A longer filter rejects more bounce but also delays recognition of short pulses.
const unsigned debounceMs = 20; // Stable time for both input edges, in milliseconds.
const byte nodeId = 1; // Match the remote station. Range: 1 to 247.

// APPLICATION LOGIC
AR44Modbus bus;
void setup() {
  // Start with all relay outputs off and enable the input pull-ups.
  AR44A04.begin(debounceMs);
  // Configure the application bus. The bootloader always uses 115200.
  bus.begin();
}
void loop() {
  // Sample once per scan. Press and release events last for this scan only.
  AR44A04.update();

  // Read FC02 at start 0, count 4. FC05 address 0 with FF00 energizes Y1. Use 0000 to
  // clear.
  // Process complete RTU frames promptly. Long blocking delays can merge requests.
  bus.poll(nodeId);
}
