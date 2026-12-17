/*
 * AEGIS X - Motor PWM baseline (Milestone 1)
 * Target: ATmega32A, 16 MHz
 * Toolchain: AVR-GCC / Microchip Studio; bare-metal C
 *
 * This is an initial motor-control demonstration. It does not yet implement
 * encoder feedback, sensor acquisition, fault thresholds, RS-485 or Modbus.
 */

#include "project_config.h"
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

/* L298 control signals: PB0 = IN1, PB1 = IN2, PB3/OC0 = ENA PWM. */
#define MOTOR_IN1 PB0
#define MOTOR_IN2 PB1
#define MOTOR_EN  PB3

static void motor_init(void)
{
    /* Configure PB0, PB1 and PB3 as outputs. */
    DDRB |= (1 << MOTOR_IN1) |
            (1 << MOTOR_IN2) |
            (1 << MOTOR_EN);

    /* Begin with both direction inputs low and PWM duty at zero. */
    PORTB &= ~((1 << MOTOR_IN1) | (1 << MOTOR_IN2));
    OCR0 = 0;

    /* Timer0: Fast PWM, non-inverting OC0, clock prescaler = 64. */
    TCCR0 = (1 << WGM00) |
            (1 << WGM01) |
            (1 << COM01) |
            (1 << CS01)  |
            (1 << CS00);
}

static void motor_forward(uint8_t speed)
{
    PORTB |= (1 << MOTOR_IN1);
    PORTB &= ~(1 << MOTOR_IN2);
    OCR0 = speed;
}

static void motor_reverse(uint8_t speed)
{
    PORTB &= ~(1 << MOTOR_IN1);
    PORTB |= (1 << MOTOR_IN2);
    OCR0 = speed;
}

static void motor_stop(void)
{
    OCR0 = 0;
    PORTB &= ~((1 << MOTOR_IN1) | (1 << MOTOR_IN2));
}

int main(void)
{
    motor_init();

    while (1)
    {
        motor_forward(80);
        _delay_ms(2000);

        motor_forward(200);
        _delay_ms(2000);

        motor_stop();
        _delay_ms(2000);

        motor_reverse(150);
        _delay_ms(2000);

        motor_stop();
        _delay_ms(3000);
    }
}
