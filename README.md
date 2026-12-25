# Eletechsup AR44A04

Arduino support for the AR44A04 four-input, four-relay RS485 controller.
This repository contains the board core, 60 editable sketches, and source for the Windows uploader.

## Install with Boards Manager

1. Use an AR44A04 with the AR44 bootloader. Move any previous manual eletechsup installation outside your sketchbook.
2. In Arduino IDE, open File > Preferences. Add the following URL to Additional Boards Manager URLs.

   https://raw.githubusercontent.com/Eletechsup-Studio/AR44A04/main/package_eletechsup_index.json

3. In Boards Manager search for **Eletechsup AR44A04** and install 0.6.0.
4. Select **Eletechsup(RS485 AR44A04)** and your USB-to-RS485 serial port.

## First upload

Disconnect relay loads. Power one board and connect an automatic-direction USB-to-RS485 adapter, A to A and B to B.
Open File > Examples > AR44A04 > 01.Basics > Blink. Close Serial Monitor and click Upload.
The LED should change every half second. Change halfPeriodMs to 250 and upload again to double the blink rate.

Windows x64 uses the included executable. Other desktop platforms require Python 3.
If the uploader waits at HELLO, briefly press RESET. The bootloader uses 115200 8N1.
Examples 33, 34, 35 and 57 run at 9600 and require this manual reset to switch sketches.

## Choose an example

- [Browse all 60 sketches](hardware/eletechsup/arm/libraries/AR44A04/examples)
- [Example list and suggested parameter edits](Examples.txt)
- [Manual installation and customization](README_EN.txt)
- [Compiled sizes](Build.csv)
- [Download the offline package with prebuilt firmware](https://github.com/Eletechsup-Studio/AR44A04/releases/download/v0.6.0/AR44A04_Arduino_V0.6.0_EN.zip)

## Hardware conventions

X1 through X4 are active low. Y1 through Y4 energize on HIGH. LED_BUILTIN is active low.
The bootloader reserves the first 4 KiB of Flash. Applications start at 0x08001000 and may use 19456 bytes.
The examples that save configuration share a single persistent record. See the manual before switching between them.
Use indicators to evaluate motion and pump examples. External interlocks and independent stop circuits are required for machinery.
