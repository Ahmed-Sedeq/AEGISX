#include "project_config.h"
#include "system_tick.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint8_t tick_pending = 0U;

void system_tick_init(void)
{
    /* Timer1 CTC mode, 100 ms period, prescaler 64. */
    TCCR1A = 0U;
    TCCR1B = 0U;
    TCNT1 = 0U;
    OCR1A = TIMER1_OCR1A_100MS;

    /* Clear a pending compare flag and enable the Timer1 compare-A interrupt. */
    TIFR = (1U << OCF1A);
    TIMSK |= (1U << OCIE1A);

    /* CTC (WGM12) + prescaler 64 (CS11 and CS10). */
    TCCR1B = (1U << WGM12) | (1U << CS11) | (1U << CS10);
}

ISR(TIMER1_COMPA_vect)
{
    if (tick_pending < 255U)
    {
        tick_pending++;
    }
}

uint8_t system_tick_take_100ms(void)
{
    uint8_t tick_available = 0U;

    /* Keep the read/decrement atomic relative to the Timer1 ISR. */
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        if (tick_pending > 0U)
        {
            tick_pending--;
            tick_available = 1U;
        }
    }

    return tick_available;
}
