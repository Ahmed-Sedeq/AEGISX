#include "project_config.h"
#include "system_tick.h"
#include <avr/interrupt.h>

static volatile uint32_t g_tick_ms = 0;

void system_tick_init(void)
{
    /* Timer1 CTC mode, prescaler = 64 -> 16 MHz / 64 / 250 = 1000 Hz (1 ms) */
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1A  = 249U;
    TCNT1  = 0;
    TIMSK |= (1 << OCIE1A);
}

uint32_t system_tick_ms(void)
{
    uint32_t now;
    uint8_t sreg = SREG;

    cli();
    now = g_tick_ms;
    SREG = sreg;

    return now;
}

ISR(TIMER1_COMPA_vect)
{
    g_tick_ms++;
}
