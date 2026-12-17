#include "project_config.h"
#include "system_tick.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint32_t milliseconds = 0UL;
static volatile uint8_t hundred_ms_pending = 0U;
static volatile uint8_t millisecond_divider = 0U;

void system_tick_init(void)
{
    TCCR1A = 0U;
    TCCR1B = 0U;
    TCNT1 = 0U;
    OCR1A = TIMER1_OCR1A_1MS;
    TIFR = (1U << OCF1A);
    TIMSK |= (1U << OCIE1A);
    TCCR1B = (1U << WGM12) | (1U << CS11) | (1U << CS10);
}

ISR(TIMER1_COMPA_vect)
{
    milliseconds++;
    millisecond_divider++;
    if (millisecond_divider >= SYSTEM_TICK_100MS_DIVISOR)
    {
        millisecond_divider = 0U;
        if (hundred_ms_pending < 255U)
        {
            hundred_ms_pending++;
        }
    }
}

uint8_t system_tick_take_100ms(void)
{
    uint8_t available = 0U;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        if (hundred_ms_pending > 0U)
        {
            hundred_ms_pending--;
            available = 1U;
        }
    }
    return available;
}

uint32_t system_tick_get_ms(void)
{
    uint32_t value;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        value = milliseconds;
    }
    return value;
}

uint32_t system_tick_get_ms_from_isr(void)
{
    return milliseconds;
}
