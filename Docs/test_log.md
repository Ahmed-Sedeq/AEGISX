# AEGIS X — Verification Log

| Milestone | Target | Node | Status | Notes |
|---|---|---|---|---|
| M1: Motor PWM + Cutoff Switch | Proteus | Node 1 | Pending | Verify forward low/high, stop, reverse, switch cut |
| M2: Encoder + LM35 + ACS712 | Proteus | Node 1 | Pending | Check RPM, 0.25V@25°C, POT-HG 50%=0A |
| M2: Local Safety Auto-Stop | Proteus | Node 1 | Pending | Raise LM35 > 60°C or POT-HG > 3A, verify stop + PD7 |
| M3: RS-485 + Modbus RTU | Proteus | Node 1 & 2 | Pending | Poll 0x01 and 0x02 at 9600 8N1 |
| Hardware Bench Test | Physical | Node 1 & 2 | Pending | Verify 16 MHz fuses, 12V cutoff, and live Modbus |
