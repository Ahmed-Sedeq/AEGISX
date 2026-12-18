#include "project_config.h"
#include "motor.h"

static void motor_pwm_enable(uint8_t speed)
{
    if (speed == 0U) {
        TCCR0 &= ~(1 << COM01);
        MOTOR_PORT &= ~(1 << MOTOR_EN_PIN);
        OCR0 = 0U;
    } else {
        OCR0 = speed;
        TCCR0 |= (1 << COM01);
    }
}

void motor_init(void)
{
    MOTOR_DDR |= (1 << MOTOR_IN1_PIN) | (1 << MOTOR_IN2_PIN) | (1 << MOTOR_EN_PIN);
    MOTOR_PORT &= ~((1 << MOTOR_IN1_PIN) | (1 << MOTOR_IN2_PIN) | (1 << MOTOR_EN_PIN));

    /* Timer0 Fast PWM, prescaler = 64 (~976.6 Hz), OC0 disconnected until run */
    OCR0  = 0U;
    TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << CS01) | (1 << CS00);
}

void motor_stop(void)
{
    motor_pwm_enable(0U);
    MOTOR_PORT &= ~((1 << MOTOR_IN1_PIN) | (1 << MOTOR_IN2_PIN));
}

void motor_forward(uint8_t speed)
{
    MOTOR_PORT |= (1 << MOTOR_IN1_PIN);
    MOTOR_PORT &= ~(1 << MOTOR_IN2_PIN);
    motor_pwm_enable(speed);
}

void motor_reverse(uint8_t speed)
{
    MOTOR_PORT &= ~(1 << MOTOR_IN1_PIN);
    MOTOR_PORT |= (1 << MOTOR_IN2_PIN);
    motor_pwm_enable(speed);
}

void motor_apply(motor_cmd_t cmd, uint8_t speed)
{
    switch (cmd) {
        case MOTOR_CMD_FORWARD:
            motor_forward(speed);
            break;
        case MOTOR_CMD_REVERSE:
            motor_reverse(speed);
            break;
        case MOTOR_CMD_STOP:
        default:
            motor_stop();
            break;
    }
}
