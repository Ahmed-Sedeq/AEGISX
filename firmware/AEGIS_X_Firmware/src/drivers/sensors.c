#include "project_config.h"
#include "adc.h"
#include "sensors.h"
#include <util/delay.h>

#define ADC_CHANNEL_LM35       0U /* PA0 / ADC0 */
#define ADC_CHANNEL_ACS712     1U /* PA1 / ADC1 */
#define ADC_FULL_SCALE_COUNTS  1024UL

static uint16_t acs712_zero_adc = 512U;

void sensors_init(void)
{
    adc_init();

    /* Allow the powered ACS712 module to settle while the motor is stopped. */
    _delay_ms(100);

    /* Startup zero calibration assumes there is no motor current at boot. */
    acs712_zero_adc = adc_read_average(ADC_CHANNEL_ACS712,
                                       ACS712_ZERO_CALIBRATION_SAMPLES);
}

void sensors_read(sensor_data_t *data)
{
    uint16_t current_delta_counts;
    uint32_t temperature_millivolts;
    uint32_t current_milliamps;

    if (data == 0)
    {
        return;
    }

    data->temperature_adc = adc_read_average(ADC_CHANNEL_LM35,
                                              ADC_AVERAGE_SAMPLES);
    data->current_adc = adc_read_average(ADC_CHANNEL_ACS712,
                                         ADC_AVERAGE_SAMPLES);

    /* LM35: 10 mV per degree C. mV is numerically equal to tenths of C. */
    temperature_millivolts = ((uint32_t)data->temperature_adc *
                              ADC_REFERENCE_MV) /
                             ADC_FULL_SCALE_COUNTS;
    data->temperature_tenths_c = (uint16_t)temperature_millivolts;

    /* ACS712: measure the absolute ADC-count difference from boot zero. */
    if (data->current_adc >= acs712_zero_adc)
    {
        current_delta_counts = data->current_adc - acs712_zero_adc;
    }
    else
    {
        current_delta_counts = acs712_zero_adc - data->current_adc;
    }

    /* Ignore a small ADC noise band around the calibrated zero point. */
    if (current_delta_counts <= ACS712_NOISE_DEADBAND_COUNTS)
    {
        current_milliamps = 0UL;
    }
    else
    {
        /*
         * mA = delta_counts * ADC_reference_mV * 1000
         *      / (1024 counts * ACS712 sensitivity mV/A)
         */
        current_milliamps = ((uint32_t)current_delta_counts *
                             ADC_REFERENCE_MV * 1000UL) /
                            (ADC_FULL_SCALE_COUNTS *
                             ACS712_SENSITIVITY_MV_PER_A);
    }

    if (current_milliamps > 65535UL)
    {
        current_milliamps = 65535UL;
    }

    data->current_milliamps = (uint16_t)current_milliamps;
}
