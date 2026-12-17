#include "project_config.h"
#include "motor.h"
#include <avr/io.h>

/* L298 control mapping shared by both project nodes. */
#define MOTOR_IN1 PB0
#define MOTOR_IN2 PB1
#define MOTOR_ENABLE_PWM PB3 /* PB3 is OC0 on ATmega32A. */

void motor_init(void)
{
    /* Set direction pins and the OC0 PWM pin as outputs. */
    DDRB |= (1U << MOTOR_IN1) |
            (1U << MOTOR_IN2) |
            (1U << MOTOR_ENABLE_PWM);

    /* Begin in a safe, stopped state. */
    PORTB &= (uint8_t)~((1U << MOTOR_IN1) | (1U << MOTOR_IN2));
    OCR0 = 0U;

    /* Timer0: Fast PWM, non-inverting OC0, prescaler = 64. */
    TCCR0 = (1U << WGM00) |
            (1U << WGM01) |
            (1U << COM01) |
            (1U << CS01)  |
            (1U << CS00);
}

void motor_forward(uint8_t pwm)
{
    /* Remove drive before changing direction inputs. */
    OCR0 = 0U;
    PORTB |= (1U << MOTOR_IN1);
    PORTB &= (uint8_t)~(1U << MOTOR_IN2);
    OCR0 = pwm;
}

void motor_reverse(uint8_t pwm)
{
    /* Remove drive before changing direction inputs. */
    OCR0 = 0U;
    PORTB &= (uint8_t)~(1U << MOTOR_IN1);
    PORTB |= (1U << MOTOR_IN2);
    OCR0 = pwm;
}

void motor_stop(void)
{
    /* Zero PWM disables the L298 enable signal; both direction inputs go LOW. */
    OCR0 = 0U;
    PORTB &= (uint8_t)~((1U << MOTOR_IN1) | (1U << MOTOR_IN2));
}
