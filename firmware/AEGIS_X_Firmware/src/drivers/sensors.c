#include "project_config.h"
#include "adc.h"
#include "sensors.h"
#include <util/delay.h>

#define ADC_FULL_SCALE_COUNTS 1024UL

static uint16_t acs712_zero_adc = 512U;

void sensors_init(void)
{
    adc_init();
    _delay_ms(100);
    /* Boot calibration assumes the motor is physically stopped and current is zero. */
    acs712_zero_adc = adc_read_average(ACS712_ADC_CHANNEL,
                                       ACS712_ZERO_CALIBRATION_SAMPLES);
}

void sensors_read(sensor_data_t *data)
{
    uint16_t delta_counts;
    uint32_t millivolts;
    uint32_t current_ma;

    if (data == 0)
    {
        return;
    }

    data->temperature_adc = adc_read_average(LM35_ADC_CHANNEL, ADC_AVERAGE_SAMPLES);
    data->current_adc = adc_read_average(ACS712_ADC_CHANNEL, ADC_AVERAGE_SAMPLES);

    /* LM35: 10 mV/C; therefore millivolts numerically equal tenths of C. */
    millivolts = ((uint32_t)data->temperature_adc * ADC_REFERENCE_MV) /
                 ADC_FULL_SCALE_COUNTS;
    data->temperature_tenths_c = (uint16_t)millivolts;

    if (data->current_adc >= acs712_zero_adc)
    {
        delta_counts = (uint16_t)(data->current_adc - acs712_zero_adc);
    }
    else
    {
        delta_counts = (uint16_t)(acs712_zero_adc - data->current_adc);
    }

    if (delta_counts <= ACS712_NOISE_DEADBAND_COUNTS)
    {
        current_ma = 0UL;
    }
    else
    {
        current_ma = ((uint32_t)delta_counts * ADC_REFERENCE_MV * 1000UL) /
                     (ADC_FULL_SCALE_COUNTS * ACS712_SENSITIVITY_MV_PER_A);
    }

    if (current_ma > 65535UL)
    {
        current_ma = 65535UL;
    }
    data->current_milliamps = (uint16_t)current_ma;
}
