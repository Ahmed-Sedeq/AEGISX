#include "project_config.h"
#include "sensors.h"
#include "adc.h"
#include "i2c.h"
#include "adxl345.h"

void sensors_init(void)
{
    adc_init();
    i2c_init();
    adxl345_init();
}

void sensors_update(sensor_data_t *out)
{
    /* LM35: 10 mV/C -> 1 mV = 0.1 C (temp_c_x10 == mV) */
    uint16_t raw_temp = adc_read_avg(ADC_CH_LM35, 8U);
    out->temp_c_x10 = (uint16_t)(((uint32_t)raw_temp * ADC_VREF_MV) / 1024UL);

    /* ACS712 (5A): 2500 mV = 0 A, 185 mV/A */
    uint16_t raw_curr = adc_read_avg(ADC_CH_ACS712, 8U);
    uint32_t mv = ((uint32_t)raw_curr * ADC_VREF_MV) / 1024UL;
    uint32_t diff_mv = (mv >= ACS712_ZERO_MV) ? (mv - ACS712_ZERO_MV)
                                              : (ACS712_ZERO_MV - mv);
    out->current_ma = (uint16_t)((diff_mv * 1000UL) / ACS712_SENS_MV_PER_A);

    /* GY-291 ADXL345 (returns 0 safely if absent in Proteus) */
    out->vibration = adxl345_read_vibration();
}
