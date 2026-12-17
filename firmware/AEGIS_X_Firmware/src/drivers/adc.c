#include "project_config.h"
#include "adc.h"
#include <avr/io.h>

void adc_init(void)
{
    DDRA &= (uint8_t)~((1U << PA0) | (1U << PA1));
    PORTA &= (uint8_t)~((1U << PA0) | (1U << PA1));

    /* AVCC reference, right-adjusted result, ADC clock = 125 kHz. */
    ADMUX = (1U << REFS0);
    ADCSRA = (1U << ADEN) | (1U << ADPS2) | (1U << ADPS1) | (1U << ADPS0);
}

uint16_t adc_read(uint8_t channel)
{
    uint8_t low;
    uint8_t high;

    ADMUX = (ADMUX & 0xF0U) | (channel & 0x0FU);
    ADCSRA |= (1U << ADSC);
    while ((ADCSRA & (1U << ADSC)) != 0U)
    {
        /* Wait for conversion completion. */
    }

    low = ADCL;
    high = ADCH;
    return (uint16_t)(((uint16_t)high << 8) | low);
}

uint16_t adc_read_average(uint8_t channel, uint8_t sample_count)
{
    uint32_t total = 0UL;
    uint8_t index;

    if (sample_count == 0U)
    {
        return 0U;
    }

    for (index = 0U; index < sample_count; index++)
    {
        total += adc_read(channel);
    }

    return (uint16_t)(total / sample_count);
}
