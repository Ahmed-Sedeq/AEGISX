# AEGIS X — Distributed Industrial Monitoring & Control Platform

Two-node ATmega32A motor monitoring and control system communicating with a PC master over RS-485 (Modbus RTU).

- **Node 01 (`0x01`):** ETA32 development board, onboard MAX487, L298 driver
- **Node 02 (`0x02`):** Standalone ATmega32A-PU, external MAX485, L298N driver
- **Per-Node Instrumentation:** GA25-370 12V 280 RPM encoder motor, LM35, ACS712 (5A), GY-291 ADXL345, hardwired 12V manual power cutoff switch

See `Docs/pinout.md` for pin mapping and `firmware/AEGIS_X_Firmware/README.md` for Microchip Studio build setup.
