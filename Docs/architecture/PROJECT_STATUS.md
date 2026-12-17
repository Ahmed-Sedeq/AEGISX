# Project status and scope

## Current firmware milestone

Milestone 1 is the motor direction and Timer0 PWM baseline. It is included under `firmware/AEGIS_X_Firmware/src/app/main.c`.

## Planned implementation order

1. Motor direction and PWM baseline.
2. Encoder pulse counting and RPM calculation.
3. LM35 temperature and ACS712 current acquisition via ADC.
4. ADXL345 communication over I2C/TWI.
5. Local fault detection and motor auto-stop.
6. UART / RS-485 direction control.
7. Modbus RTU slave protocol and CRC-16.

Third node, machine learning, Digital Twin and motor takeover between nodes are outside the current deadline scope.
