# AEGIS X Firmware Project

**Target:** ATmega32A, intended 16 MHz external clock  
**Toolchain:** Microchip Studio / AVR-GCC, bare-metal C  
**Architecture:** one shared source tree; build separately for Node 01 and Node 02.

## Project files

```text
AEGIS_X_Firmware/
├── include/
│   ├── project_config.h
│   ├── motor.h
│   ├── adc.h
│   ├── sensors.h
│   ├── encoder.h
│   └── system_tick.h
├── src/
│   ├── app/
│   │   └── main.c
│   └── drivers/
│       ├── motor.c
│       ├── adc.c
│       ├── sensors.c
│       ├── encoder.c
│       └── system_tick.c
└── build/
    ├── node01/
    └── node02/
```

## Add files to Microchip Studio

1. Create one **GCC C Executable Project** targeting **ATmega32A** in this directory.
2. Add `src/app/main.c` and every `.c` file in `src/drivers/` to the project.
3. Add `include/` to the compiler's include search path.
4. Keep the header files in `include/`; they are included by the source files and do not need to be compiled as separate translation units.
5. Set `NODE_ID` in `include/project_config.h` to `1` or `2`, then build with F7.
6. Save each verified HEX separately under `build/node01/` or `build/node02/`.

Do not create two independent application codebases. Compile the same source tree twice with the appropriate node configuration.

## Current implementation

- Timer0 Fast PWM on PB3/OC0 and L298 direction on PB0/PB1.
- Timer1 CTC system tick every 100 ms.
- Encoder Channel A rising-edge interrupt on PD2/INT0.
- Encoder Channel B on PD5 for Node 01 and PD3 for Node 02.
- ADC acquisition on PA0/ADC0 (LM35) and PA1/ADC1 (ACS712).
- Startup zero calibration for the ACS712 while the motor is stopped.
- Software over-temperature and sustained over-current shutdown.
- Optional motor demonstration sequence, disabled by default.

See `docs/firmware/MILESTONE_2_IMPLEMENTATION.md` for configuration assumptions and test instructions.

## Important unverified configuration

`ENCODER_PULSES_PER_OUTPUT_REV` is intentionally `0` until the exact encoder's pulse count per **gearbox output-shaft revolution** is confirmed. In this state the firmware compiles with a warning and reports 0 RPM rather than inventing a value. Set the correct value before treating RPM as calibrated.

Safety thresholds in `project_config.h` are provisional demonstration values. Verify them against the exact motor, sensor placement, measured operating current, startup current, and project test plan. They do not replace the physical motor power cutoff or correctly selected fuses.
