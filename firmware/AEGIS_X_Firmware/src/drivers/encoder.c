#include "project_config.h"
#include "encoder.h"
#include <avr/interrupt.h>

static volatile uint32_t g_pulse_count = 0;
static volatile int8_t   g_direction   = 0;
static uint32_t g_last_calc_ms         = 0;
static uint16_t g_rpm                  = 0;

void encoder_init(void)
{
    /* Inputs with internal pull-ups enabled */
    ENC_A_DDR  &= ~(1 << ENC_A_PIN);
    ENC_A_PORT |=  (1 << ENC_A_PIN);

    ENC_B_DDR  &= ~(1 << ENC_B_PIN);
    ENC_B_PORT |=  (1 << ENC_B_PIN);

    /* INT0 on rising edge */
    MCUCR |= (1 << ISC01) | (1 << ISC00);
    GIFR  |= (1 << INTF0);
    GICR  |= (1 << INT0);
}

void encoder_update(uint32_t now_ms)
{
    uint32_t elapsed = now_ms - g_last_calc_ms;
    if (elapsed < ENCODER_SAMPLE_MS) {
        return;
    }
    g_last_calc_ms = now_ms;

    uint32_t pulses;
    uint8_t sreg = SREG;
    cli();
    pulses = g_pulse_count;
    g_pulse_count = 0;
    SREG = sreg;

    if (pulses == 0UL) {
        g_rpm = 0U;
        g_direction = 0;
    } else {
        uint32_t rpm = (pulses * 60000UL) / (elapsed * ENCODER_PPR);
        g_rpm = (rpm > 65535UL) ? 65535U : (uint16_t)rpm;
    }
}

uint16_t encoder_get_rpm(void)
{
    return g_rpm;
}

int8_t encoder_get_direction(void)
{
    return g_direction;
}

ISR(INT0_vect)
{
    g_pulse_count++;
    g_direction = (ENC_B_PINR & (1 << ENC_B_PIN)) ? -1 : 1;
}
