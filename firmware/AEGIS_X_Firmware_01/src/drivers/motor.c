#include "project_config.h"
#include "motor.h"
#include <avr/io.h>

void motor_init(void)
{
    DDRB |= (1U << MOTOR_IN1_BIT) | (1U << MOTOR_IN2_BIT) | (1U << MOTOR_PWM_BIT);
    PORTB &= (uint8_t)~((1U << MOTOR_IN1_BIT) | (1U << MOTOR_IN2_BIT));
    OCR0 = 0U;

    /* Timer0 Fast PWM, non-inverting OC0, prescaler 64 (~976.56 Hz). */
    TCCR0 = (1U << WGM00) | (1U << WGM01) | (1U << COM01) |
            (1U << CS01) | (1U << CS00);
}

void motor_forward(uint8_t pwm)
{
    OCR0 = 0U;
    PORTB |= (1U << MOTOR_IN1_BIT);
    PORTB &= (uint8_t)~(1U << MOTOR_IN2_BIT);
    OCR0 = pwm;
}

void motor_reverse(uint8_t pwm)
{
    OCR0 = 0U;
    PORTB &= (uint8_t)~(1U << MOTOR_IN1_BIT);
    PORTB |= (1U << MOTOR_IN2_BIT);
    OCR0 = pwm;
}

void motor_stop(void)
{
    OCR0 = 0U;
    PORTB &= (uint8_t)~((1U << MOTOR_IN1_BIT) | (1U << MOTOR_IN2_BIT));
}
