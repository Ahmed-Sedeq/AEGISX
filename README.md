# AEGIS X — Lean Project Structure

A minimal starter for the two-node ATmega32A project.

## Structure
- `Drivers/`: shared low-level and module drivers.
- `Node01_ETA32/`: Node 01 application and board configuration.
- `Node02_ATmega32A/`: Node 02 application and board configuration.
- `Proteus/`: simulation projects.
- `Docs/`: pin mappings and test notes.

Keep the same driver interfaces where possible, but define each board's pin
mapping in its own `config.h`. Verify the ETA32 pinout before using it.

## Implement in this order
1. GPIO
2. PWM + L298 motor control
3. ADC + LM35/ACS712
4. Encoder
5. UART / RS-485
6. ADXL345 (after the core works)
