# AEGIS X Firmware Project

Target: ATmega32A, 16 MHz external clock, AVR-GCC / Microchip Studio, bare-metal C.
Arduino code and libraries are not used.

## Create/open in Microchip Studio

1. In Microchip Studio, create a **GCC C Executable Project** targeting **ATmega32A**.
2. Save the project in this directory: `firmware/AEGIS_X_Firmware/`.
3. Add `src/app/main.c` to the project and add `include/` to the compiler include directories if the IDE does not find headers automatically.
4. Set `NODE_ID` in `include/project_config.h` to `1` or `2` for the target build.
5. Build with F7. Keep the generated HEX in the IDE's normal output directory, then copy the final image to `build/node01/` or `build/node02/` with the corresponding name.

The IDE-generated `.cproj` (and optional `.atsln`) belongs in this same `AEGIS_X_Firmware/` directory. Do not create a separate Microchip Studio project per node.

## Build outputs

- Node 01: `build/node01/node01_eta32.hex`
- Node 02: `build/node02/node02_atmega32a.hex`

Only label a HEX as final after a successful build. Record simulation and physical test results separately in `docs/testing/`.
