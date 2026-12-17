#include "adc.h"
#include <avr/io.h>

void adc_init(void)
{
    /* PA0/ADC0 and PA1/ADC1 must be configured as analog inputs. */
    DDRA &= (uint8_t)~((1U << PA0) | (1U << PA1));
    PORTA &= (uint8_t)~((1U << PA0) | (1U << PA1));

    /* Select AVCC as ADC reference; start with ADC channel 0 selected. */
    ADMUX = (1U << REFS0);

    /* Enable ADC; ADC clock = 16 MHz / 128 = 125 kHz. */
    ADCSRA = (1U << ADEN) |
             (1U << ADPS2) |
             (1U << ADPS1) |
             (1U << ADPS0);
}

uint16_t adc_read(uint8_t channel)
{
    uint8_t adc_low;
    uint8_t adc_high;

    /* Change only MUX bits; preserve reference-selection bits. */
    ADMUX = (ADMUX & 0xF0U) | (channel & 0x0FU);

    /* Start one conversion and wait until ADSC clears. */
    ADCSRA |= (1U << ADSC);
    while ((ADCSRA & (1U << ADSC)) != 0U)
    {
        /* Conversion is in progress. */
    }

    /* AVR requires ADCL to be read before ADCH for a 10-bit result. */
    adc_low = ADCL;
    adc_high = ADCH;

    return (uint16_t)(((uint16_t)adc_high << 8) | adc_low);
}

uint16_t adc_read_average(uint8_t channel, uint8_t sample_count)
{
    uint32_t sum = 0UL;
    uint8_t sample;

    if (sample_count == 0U)
    {
        return 0U;
    }

    for (sample = 0U; sample < sample_count; sample++)
    {
        sum += adc_read(channel);
    }

    return (uint16_t)(sum / sample_count);
}
