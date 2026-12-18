#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <stdint.h>

/* 1 = Node 01 (ETA32 board), 2 = Node 02 (Standalone ATmega32A-PU) */
#define NODE_ID                 1

#if (NODE_ID != 1) && (NODE_ID != 2)
#error "NODE_ID must be 1 or 2"
#endif

/* 0 = Normal Modbus RTU slave mode, 1 = Standalone motor demo loop */
#define APP_DEMO_MODE           0

/* ---------------- Motor Driver (L298) ---------------- */
#define MOTOR_DDR               DDRB
#define MOTOR_PORT              PORTB
#define MOTOR_IN1_PIN           PB0
#define MOTOR_IN2_PIN           PB1
#define MOTOR_EN_PIN            PB3     /* OC0 */

/* ---------------- Encoder ---------------- */
#define ENC_A_DDR               DDRD
#define ENC_A_PORT              PORTD
#define ENC_A_PIN               PD2     /* INT0 */

#define ENC_B_DDR               DDRD
#define ENC_B_PORT              PORTD
#define ENC_B_PINR              PIND
#if (NODE_ID == 1)
#define ENC_B_PIN               PD5     /* Keeps PD3 free for ETA32 MAX487 */
#else
#define ENC_B_PIN               PD3
#endif

#define ENCODER_PPR             360UL   /* Adjust to measured output-shaft PPR */
#define ENCODER_SAMPLE_MS       250UL

/* ---------------- Analog Sensors ---------------- */
#define ADC_CH_LM35             0U      /* PA0 / ADC0 */
#define ADC_CH_ACS712           1U      /* PA1 / ADC1 */
#define ADC_VREF_MV             5000UL
#define ACS712_ZERO_MV          2500UL
#define ACS712_SENS_MV_PER_A    185UL   /* 5A module */

/* ---------------- I2C / ADXL345 ---------------- */
#define ADXL345_I2C_ADDR        0x53U
#define I2C_TIMEOUT_LIMIT       20000U

/* ---------------- RS-485 & Modbus RTU ---------------- */
#define MODBUS_SLAVE_ID         ((uint8_t)NODE_ID)
#define MODBUS_BAUD             9600UL
#define MODBUS_FRAME_GAP_MS     5UL

#if (NODE_ID == 1)
#define RS485_DIR_DDR           DDRD
#define RS485_DIR_PORT          PORTD
#define RS485_DIR_PIN           PD3     /* ETA32 onboard MAX487 DE/RE */
#else
#define RS485_DIR_DDR           DDRB
#define RS485_DIR_PORT          PORTB
#define RS485_DIR_PIN           PB2     /* Node 2 external MAX485 DE/RE */
#endif

/* ---------------- Status LED & Cutoff Sense ---------------- */
#define STATUS_LED_DDR          DDRD
#define STATUS_LED_PORT         PORTD
#define STATUS_LED_PIN          PD7

/* ---------------- Local Safety Thresholds ---------------- */
#define SAFETY_TEMP_MAX_X10     600U    /* 60.0 C */
#define SAFETY_CURRENT_MAX_MA   3000U   /* 3.0 A  */
#define SAFETY_VIB_MAX          400U    /* Relative ADXL345 delta */

/* ---------------- Task Intervals ---------------- */
#define SENSOR_UPDATE_MS        100UL

#endif /* PROJECT_CONFIG_H */
