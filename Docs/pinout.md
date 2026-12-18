# AEGIS X — Frozen ATmega32A Pinout (16 MHz)

| Subsystem | Signal | AVR Pin | DIP-40 Pin | Notes |
|---|---|---|---|---|
| L298 Motor | IN1 | PB0 | 1 | Direction 1 |
| L298 Motor | IN2 | PB1 | 2 | Direction 2 |
| L298 Motor | ENA | PB3 (OC0) | 4 | Timer0 Fast PWM (~977 Hz) |
| Encoder | Channel A | PD2 (INT0) | 16 | Rising-edge pulse interrupt |
| Encoder | Channel B | PD5 (Node 1) / PD3 (Node 2) | 19 / 17 | Read inside INT0 ISR |
| LM35 | VOUT | PA0 (ADC0) | 40 | 10 mV/°C; AVCC=5V, AREF=100nF |
| ACS712 (5A) | OUT | PA1 (ADC1) | 39 | 2.5V = 0A, 185 mV/A (POT-HG in Proteus) |
| ADXL345 | SCL / SDA | PC0 / PC1 | 22 / 23 | 4.7k pull-ups; address 0x53 (ETA32 IIC DIP OFF) |
| RS-485 | RO / DI | PD0 / PD1 | 14 / 15 | UART 9600 8N1 (ETA32 CH340/RS232 DIP OFF) |
| RS-485 | DE + /RE | PD3 (Node 1) / PB2 (Node 2) | 17 / 3 | LOW = RX, HIGH = TX |
| Status LED | Fault LED | PD7 | 21 | Active HIGH via 330 Ohm to GND |
| Cutoff | 12V Switch | Hardwired | — | Series inline on +12V to L298 VS (PD4 reserved) |
