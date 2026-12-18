#include "project_config.h"
#include "adc.h"

void adc_init(void)
{
    /* Reference = AVCC (5V), right-adjusted */
    ADMUX = (1 << REFS0);

    /* Enable ADC, prescaler = 128 -> 16 MHz / 128 = 125 kHz */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0U) | (channel & 0x07U);
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) {
        /* wait for conversion */
    }
    return ADC;
}

uint16_t adc_read_avg(uint8_t channel, uint8_t samples)
{
    uint32_t sum = 0;
    if (samples == 0U) {
        samples = 1U;
    }

    for (uint8_t i = 0; i < samples; i++) {
        sum += adc_read(channel);
    }
    return (uint16_t)(sum / samples);
}
