Eletechsup(RS485 AR44A04) | Arduino examples 0.7.3 | Windows
=============================================================
Use this package with an AR44A04 board running the AR44 bootloader.
Examples.txt lists all 61 sketches with an editing tip for each one.

KEY / PC0
Example 61 KeyButton lights the LED while pressed. Requires PC0 GPIO mode.
On legacy RESET boards a button press still causes hardware reset.
Use one isolated board. Automatic upload requires a compatible running sketch. For recovery on Boot 0.4, hold KEY while powering on for 0.5 s, release when the LED lights, then upload. Older boards may require a power cycle during the handshake.
Holding KEY for five seconds in factory F01 RC8 restores settings and reboots.
This is not an upload shortcut. Installing a sketch replaces F01.

INSTALL AND OPEN A SKETCH
1. Install Arduino IDE.
2. Windows x64 uses the included native ar44upload.exe. The offline
   package uses the same Arduino SAMD Boards ARM GCC 7-2017q4 compiler
   as version 0.5.1. Linux and macOS use python3 with bundled pySerial.
3. Find Sketchbook location in File > Preferences. Close Arduino IDE.
   Back up your old eletechsup folder outside the sketchbook hardware folder.
   Copy hardware/eletechsup into the sketchbook hardware folder. Check for
   <Sketchbook>/hardware/eletechsup/arm/boards.txt and restart the IDE.
4. Choose Eletechsup(RS485 AR44A04) and the USB-RS485 adapter's port.
   Connect A to A and B to B, power one board and disconnect external loads.
5. Choose File > Examples > AR44A04, or open a sketch directly under
   hardware/eletechsup/arm/libraries/AR44A04/examples.
   For example 25 open 03.Timers/IndependentTimers/IndependentTimers.ino.
   Save a copy in your sketchbook before changing the example.

CHANGE ONE CHANNEL FROM TWO TO FIVE SECONDS
In example 25, find USER SETTINGS. The four entries represent Y1 to Y4.
Original: const unsigned ms[] = {1000, 2000, 3000, 4000};
Edited:   const unsigned ms[] = {1000, 5000, 3000, 4000};
Keep four entries, the braces, commas and final semicolon. Use whole numbers
without thousands separators. A minute is 60000 ms. Keep intervals below
2147483648 ms. Press Verify, close Serial Monitor, then click Upload.
Briefly activate X2. Y2 should stay on for five seconds. A second press
during that interval restarts it. X1, X3 and X4 retain their original times.

OTHER COMMON CHANGES
- Example 02: set sourcePin = X2 and targetPin = Y3. Use X1-X4 for inputs
  and Y1-Y4 for outputs. The library returns true for an active low input.
- Example 21: cycles = 3, onMs = 1000 and offMs = 2000 produce three
  one-second pulses separated by two-second pauses. X2 stops the sequence.
- Example 16: initialMask adds the weights 1, 2, 4 and 8. Use 0 for all off.
- Example 33: nodeId = 7 changes the slave address. Change the master too.
  Examples 33, 34, 35 and 57 use 9600 8N1.

  The slave supports FC01/02 (four bits), FC05 (single coil) and FC03/06
  (one holding register at address 0). Use one master per bus.
- Examples 51, 52, 53 and 57 share one persistent record. Saving another
  example's settings replaces it. Uploading a sketch leaves that record
  intact. Example 53 changes only the pulse setting used by example 51.
- Use indicators for motion, pumps and sequencing examples. Some sketches
  energize outputs at startup. Provide independent interlocks, emergency
  stops and appropriate load protection before connecting machinery.



Arduino application runtime source is included. This package does not install a bootloader.
