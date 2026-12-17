#ifndef AEGIS_PROJECT_CONFIG_H
#define AEGIS_PROJECT_CONFIG_H

/* AEGIS X frozen hardware mapping for ATmega32A, 16 MHz. */
#define F_CPU 16000000UL

#ifndef NODE_ID
#define NODE_ID 2U
#endif

#if (NODE_ID != 1U) && (NODE_ID != 2U)
#error "NODE_ID must be 1 (ETA32) or 2 (standalone ATmega32A)"
#endif

#if NODE_ID == 1U
#define MODBUS_SLAVE_ID                 0x01U
#define RS485_DE_PORT                  D
#define RS485_DE_BIT                   PD3
#define ENCODER_CHANNEL_B_BIT          PD5
#else
#define MODBUS_SLAVE_ID                 0x02U
#define RS485_DE_PORT                  B
#define RS485_DE_BIT                   PB2
#define ENCODER_CHANNEL_B_BIT          PD3
#endif

/* Fixed pins shared by both nodes. */
#define MOTOR_IN1_BIT                   PB0
#define MOTOR_IN2_BIT                   PB1
#define MOTOR_PWM_BIT                   PB3       /* OC0 */
#define ENCODER_CHANNEL_A_BIT           PD2       /* INT0 */
#define LM35_ADC_CHANNEL                 0U        /* PA0 / ADC0 */
#define ACS712_ADC_CHANNEL               1U        /* PA1 / ADC1 */
#define ADXL345_I2C_ADDRESS              0x53U
#define STATUS_LED_BIT                   PD7
#define STOP_STATUS_RESERVED_BIT         PD4       /* Not connected in this schematic. */

/* ADC and sensor calibration. Measure AVCC; nominal design value is 5.00 V. */
#define ADC_REFERENCE_MV                 5000UL
#define ADC_AVERAGE_SAMPLES              8U
#define ACS712_SENSITIVITY_MV_PER_A      185UL     /* ACS712-05B nominal sensitivity */
#define ACS712_ZERO_CALIBRATION_SAMPLES  32U
#define ACS712_NOISE_DEADBAND_COUNTS     2U

/* Set to measured Channel-A rising edges per gearbox OUTPUT revolution.
 * Keep zero until the exact encoder/gearbox value is verified. */
#define ENCODER_PULSES_PER_OUTPUT_REV    0UL
#define ENCODER_DIRECTION_INVERT         0U
#define ENCODER_ENABLE_INTERNAL_PULLUPS  0U

/* Timer1 CTC tick: 1 ms at 16 MHz / 64, OCR1A = 249. */
#define TIMER1_OCR1A_1MS                 249U
#define SYSTEM_TICK_100MS_DIVISOR        100U

/* Modbus RTU serial configuration: 9600 baud, 8 data bits, no parity, 1 stop. */
#define UART_UBRR_9600                   103U
#define MODBUS_RX_BUFFER_SIZE            64U
#define MODBUS_FRAME_GAP_MS              5U
#define MODBUS_INTERCHAR_TIMEOUT_MS      2U

/* Provisional software limits. Validate with actual motor and sensor readings. */
#define OVERTEMP_LIMIT_TENTHS_C          700U     /* 70.0 C */
#define OVERCURRENT_LIMIT_MA             1200UL   /* 1.2 A provisional */
#define OVERCURRENT_CONFIRMATION_SAMPLES 3U       /* 3 x 100 ms */
#define HIGH_VIBRATION_LIMIT_RAW         0U       /* 0 disables until calibrated */

/* Safe default: no automatic motor start. Enable only for supervised demo tests. */
#ifndef MOTOR_DEMO_MODE
#define MOTOR_DEMO_MODE                  0U
#endif

#endif /* AEGIS_PROJECT_CONFIG_H */
