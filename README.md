# Eletechsup AR44A04

Arduino support for the AR44A04 four-input, four-relay RS485 controller.
This repository contains the board core, 61 editable sketches, and source for the Windows uploader.

## Install with Boards Manager

1. Use an AR44A04 with the AR44 bootloader. Move any previous manual eletechsup installation outside your sketchbook.
2. In Arduino IDE, open File > Preferences. Add the following URL to Additional Boards Manager URLs.

   https://raw.githubusercontent.com/Eletechsup-Studio/AR44A04/main/package_eletechsup_index.json

3. In Boards Manager search for **Eletechsup AR44A04** and install 0.7.3.
4. Select **Eletechsup(RS485 AR44A04)** and your USB-to-RS485 serial port.

## First upload

Disconnect relay loads. Power one board and connect an automatic-direction USB-to-RS485 adapter, A to A and B to B.
Open File > Examples > AR44A04 > 01.Basics > Blink. Close Serial Monitor and click Upload.
The LED should change every half second. Change halfPeriodMs to 250 and upload again to double the blink rate.

Windows x64 uses the included executable. Other desktop platforms require Python 3.
Use one isolated board. Automatic upload requires a compatible running sketch. For recovery on Boot 0.4, hold KEY while powering on for 0.5 s, release when the LED lights, then upload. Older boards may require a power cycle during the handshake.

## KEY on PC0

Open [61 KeyButton](hardware/eletechsup/arm/libraries/AR44A04/examples/01.Basics/KeyButton/KeyButton.ino). Use `pinMode(KEY, INPUT_PULLUP)` and `digitalRead(KEY) == LOW`. The example lights the LED while pressed and never changes settings.

Requires PC0 configured as GPIO by the board manufacturer. The Arduino package does not change option bytes. On an old board PC0 may still be hardware RESET, even after a sketch update.

[Factory F01 RC8](firmware/AR44A04_F01) is separate from the 61 examples. Release KEY after startup, then hold it continuously for five seconds to restore the default F01 settings and reboot (ID 1, 9600 8N1). This releases the relays. It cannot reinstall a sketch you replaced. Do not hold KEY while F01 is already running to start an upload.

## Choose an example

- [Browse all 61 sketches](hardware/eletechsup/arm/libraries/AR44A04/examples)
- [Example list and suggested parameter edits](Examples.txt)
- [Manual installation and customization](README_EN.txt)
- [Compiled sizes](Build.csv)
- [Download the offline Arduino package](https://github.com/Eletechsup-Studio/AR44A04/raw/main/releases/AR44A04_Arduino_V0.7.3_EN.zip)

## Hardware conventions

X1 through X4 are active low. Y1 through Y4 energize on HIGH. LED_BUILTIN is active low.
The bootloader reserves the first 4 KiB of Flash. Applications start at 0x08001000 and may use 19456 bytes.
The examples that save configuration share a single persistent record. See the manual before switching between them.
Use indicators to evaluate motion and pump examples. External interlocks and independent stop circuits are required for machinery.

Arduino application runtime source is included. This package does not install a bootloader.
