#include "project_config.h"
#include "encoder.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <limits.h>

#define ENCODER_CHANNEL_A PD2 /* INT0 on both nodes. */

#if NODE_ID == 1
#define ENCODER_CHANNEL_B PD5 /* Node 01: PD3 is used by onboard MAX487 DE/RE. */
#else
#define ENCODER_CHANNEL_B PD3 /* Node 02: external MAX485 DE/RE is on PB2. */
#endif

#if ENCODER_PULSES_PER_OUTPUT_REV == 0UL
#warning "Set ENCODER_PULSES_PER_OUTPUT_REV before using RPM values."
#endif

static volatile int32_t encoder_signed_pulses = 0;
static volatile int16_t signed_rpm = 0;

void encoder_init(void)
{
    /* Encoder channels are inputs. */
    DDRD &= (uint8_t)~((1U << ENCODER_CHANNEL_A) |
                       (1U << ENCODER_CHANNEL_B));

#if ENCODER_ENABLE_INTERNAL_PULLUPS
    /* Enable pull-ups only when compatible with the encoder output stage. */
    PORTD |= (1U << ENCODER_CHANNEL_A) | (1U << ENCODER_CHANNEL_B);
#else
    PORTD &= (uint8_t)~((1U << ENCODER_CHANNEL_A) |
                        (1U << ENCODER_CHANNEL_B));
#endif

    /* INT0 triggers on rising edge of encoder Channel A. */
    MCUCR = (MCUCR & (uint8_t)~((1U << ISC01) | (1U << ISC00))) |
            (1U << ISC01) | (1U << ISC00);

    /* Clear any pending INT0 flag, then enable INT0. */
    GIFR = (1U << INTF0);
    GICR |= (1U << INT0);
}

ISR(INT0_vect)
{
    int8_t direction_step;

    /* On a rising Channel-A edge, Channel-B phase indicates direction. */
    direction_step = ((PIND & (1U << ENCODER_CHANNEL_B)) != 0U) ? 1 : -1;

#if ENCODER_DIRECTION_INVERT
    direction_step = (int8_t)-direction_step;
#endif

    encoder_signed_pulses += direction_step;
}

void encoder_update_rpm(void)
{
    int32_t pulse_delta;
#if ENCODER_PULSES_PER_OUTPUT_REV > 0UL
    int64_t calculated_rpm;
#endif

    /* Atomically copy and clear the pulse count accumulated over one second. */
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        pulse_delta = encoder_signed_pulses;
        encoder_signed_pulses = 0;
    }

#if ENCODER_PULSES_PER_OUTPUT_REV > 0UL
    calculated_rpm = ((int64_t)pulse_delta * 60LL) /
                     (int64_t)ENCODER_PULSES_PER_OUTPUT_REV;

    if (calculated_rpm > INT16_MAX)
    {
        calculated_rpm = INT16_MAX;
    }
    else if (calculated_rpm < INT16_MIN)
    {
        calculated_rpm = INT16_MIN;
    }

    signed_rpm = (int16_t)calculated_rpm;
#else
    /* Do not fabricate a speed while the encoder PPR is unknown. */
    (void)pulse_delta;
    signed_rpm = 0;
#endif
}

int16_t encoder_get_signed_rpm(void)
{
    int16_t rpm_snapshot;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        rpm_snapshot = signed_rpm;
    }

    return rpm_snapshot;
}
