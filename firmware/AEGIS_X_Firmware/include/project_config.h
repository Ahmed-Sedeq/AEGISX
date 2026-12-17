#ifndef AEGIS_PROJECT_CONFIG_H
#define AEGIS_PROJECT_CONFIG_H

/*
 * AEGIS X project-wide configuration.
 * Target: ATmega32A, external 16 MHz clock.
 * These values describe the intended hardware; they do not set clock fuses.
 */
#define F_CPU 16000000UL

/* Select the target build: 1 = ETA32 Node 01, 2 = standalone Node 02. */
#ifndef NODE_ID
#define NODE_ID 2
#endif

#if (NODE_ID != 1) && (NODE_ID != 2)
#error "NODE_ID must be either 1 or 2"
#endif

/* ADC reference: AVCC. Measure the actual AVCC rail and adjust if needed. */
#define ADC_REFERENCE_MV                    5000UL
#define ADC_AVERAGE_SAMPLES                 8U

/* ACS712-05B nominal sensitivity from the project hardware handoff. */
#define ACS712_SENSITIVITY_MV_PER_A         185UL
#define ACS712_ZERO_CALIBRATION_SAMPLES     32U
#define ACS712_NOISE_DEADBAND_COUNTS        2U

/* Encoder configuration.
 * Set this to the measured number of Channel-A rising edges per OUTPUT-shaft
 * revolution. Zero deliberately disables RPM calculation until verified.
 */
#define ENCODER_PULSES_PER_OUTPUT_REV       0UL
#define ENCODER_DIRECTION_INVERT            0U

/*
 * Enable internal pull-ups only after checking the encoder output type.
 * Leave disabled for push-pull outputs; enable for open-collector outputs
 * only when a pull-up to the MCU's 5 V logic rail is appropriate.
 */
#define ENCODER_ENABLE_INTERNAL_PULLUPS     0U

/* 100 ms system tick: Timer1 CTC, prescaler 64, OCR1A = 24999 at 16 MHz. */
#define SYSTEM_TICK_HZ                      10U
#define TIMER1_OCR1A_100MS                  24999U

/*
 * Initial demo thresholds — VERIFY against the exact motor/sensor and tests.
 * Over-current must persist for 3 x 100 ms samples before latching a fault.
 * These software limits are not a substitute for a fuse or physical cutoff.
 */
#define OVERTEMP_LIMIT_TENTHS_C             700U   /* 70.0 degrees C */
#define OVERCURRENT_LIMIT_MA               1200UL /* 1.2 A, provisional */
#define OVERCURRENT_CONFIRMATION_SAMPLES    3U

/* 0 = safe default: do not start the motor automatically at boot.
 * Set to 1 only for a controlled Proteus / supervised bench demonstration.
 */
#ifndef MOTOR_DEMO_MODE
#define MOTOR_DEMO_MODE                     0U
#endif

#endif /* AEGIS_PROJECT_CONFIG_H */
