#include "project_config.h"
#include "encoder.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <limits.h>

static volatile int32_t encoder_signed_pulses = 0;
static volatile int16_t encoder_signed_rpm = 0;

#if ENCODER_PULSES_PER_OUTPUT_REV == 0UL
#warning "Set ENCODER_PULSES_PER_OUTPUT_REV to the verified output-shaft PPR before using RPM."
#endif

void encoder_init(void)
{
    DDRD &= (uint8_t)~((1U << ENCODER_CHANNEL_A_BIT) | (1U << ENCODER_CHANNEL_B_BIT));
#if ENCODER_ENABLE_INTERNAL_PULLUPS
    PORTD |= (1U << ENCODER_CHANNEL_A_BIT) | (1U << ENCODER_CHANNEL_B_BIT);
#else
    PORTD &= (uint8_t)~((1U << ENCODER_CHANNEL_A_BIT) | (1U << ENCODER_CHANNEL_B_BIT));
#endif

    /* INT0 on PD2, rising edge. Channel B is sampled inside the ISR. */
    MCUCR = (MCUCR & (uint8_t)~((1U << ISC01) | (1U << ISC00))) |
            (1U << ISC01) | (1U << ISC00);
    GIFR = (1U << INTF0);
    GICR |= (1U << INT0);
}

ISR(INT0_vect)
{
    int8_t step = ((PIND & (1U << ENCODER_CHANNEL_B_BIT)) != 0U) ? 1 : -1;
#if ENCODER_DIRECTION_INVERT
    step = (int8_t)-step;
#endif
    encoder_signed_pulses += step;
}

void encoder_update_rpm(void)
{
    int32_t pulse_delta;
#if ENCODER_PULSES_PER_OUTPUT_REV > 0UL
    int64_t rpm;
#endif

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        pulse_delta = encoder_signed_pulses;
        encoder_signed_pulses = 0;
    }

#if ENCODER_PULSES_PER_OUTPUT_REV > 0UL
    rpm = ((int64_t)pulse_delta * 60LL) / (int64_t)ENCODER_PULSES_PER_OUTPUT_REV;
    if (rpm > INT16_MAX) rpm = INT16_MAX;
    if (rpm < INT16_MIN) rpm = INT16_MIN;
    encoder_signed_rpm = (int16_t)rpm;
#else
    (void)pulse_delta;
    encoder_signed_rpm = 0;
#endif
}

int16_t encoder_get_signed_rpm(void)
{
    int16_t result;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        result = encoder_signed_rpm;
    }
    return result;
}
