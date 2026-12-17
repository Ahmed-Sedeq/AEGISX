#include "project_config.h"
#include "adxl345.h"
#include "twi.h"
#include <stdint.h>

#define ADXL345_REG_DEVID       0x00U
#define ADXL345_REG_BW_RATE     0x2CU
#define ADXL345_REG_POWER_CTL   0x2DU
#define ADXL345_REG_DATA_FORMAT 0x31U
#define ADXL345_REG_DATAX0      0x32U
#define ADXL345_DEVICE_ID       0xE5U
#define ADXL345_ONE_G_COUNTS    256U

static uint8_t adxl_available = 0U;

static uint8_t adxl_write_register(uint8_t reg, uint8_t value)
{
    uint8_t ok = twi_start((uint8_t)(ADXL345_I2C_ADDRESS << 1));
    if (ok) ok = twi_write(reg);
    if (ok) ok = twi_write(value);
    twi_stop();
    return ok;
}

static uint8_t adxl_read_register(uint8_t reg, uint8_t *value)
{
    uint8_t ok = twi_start((uint8_t)(ADXL345_I2C_ADDRESS << 1));
    if (ok) ok = twi_write(reg);
    if (ok) ok = twi_start((uint8_t)((ADXL345_I2C_ADDRESS << 1) | 1U));
    if (ok) ok = twi_read_nack(value);
    twi_stop();
    return ok;
}

static uint8_t adxl_read_axes(int16_t *x, int16_t *y, int16_t *z)
{
    uint8_t raw[6];
    uint8_t index;
    uint8_t ok = twi_start((uint8_t)(ADXL345_I2C_ADDRESS << 1));
    if (ok) ok = twi_write(ADXL345_REG_DATAX0);
    if (ok) ok = twi_start((uint8_t)((ADXL345_I2C_ADDRESS << 1) | 1U));
    for (index = 0U; ok && (index < 5U); index++)
    {
        ok = twi_read_ack(&raw[index]);
    }
    if (ok) ok = twi_read_nack(&raw[5]);
    twi_stop();

    if (!ok) return 0U;
    *x = (int16_t)((uint16_t)raw[1] << 8 | raw[0]);
    *y = (int16_t)((uint16_t)raw[3] << 8 | raw[2]);
    *z = (int16_t)((uint16_t)raw[5] << 8 | raw[4]);
    return 1U;
}

static uint32_t integer_sqrt(uint32_t value)
{
    uint32_t result = 0UL;
    uint32_t bit = 1UL << 30;
    while (bit > value) bit >>= 2;
    while (bit != 0UL)
    {
        if (value >= result + bit)
        {
            value -= result + bit;
            result = (result >> 1) + bit;
        }
        else
        {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

uint8_t adxl345_init(void)
{
    uint8_t id = 0U;
    twi_init();
    adxl_available = 0U;

    if (!adxl_read_register(ADXL345_REG_DEVID, &id) || (id != ADXL345_DEVICE_ID))
    {
        return 0U;
    }

    /* 100 Hz output rate, full-resolution +/-2 g, measurement mode. */
    if (!adxl_write_register(ADXL345_REG_BW_RATE, 0x0AU)) return 0U;
    if (!adxl_write_register(ADXL345_REG_DATA_FORMAT, 0x08U)) return 0U;
    if (!adxl_write_register(ADXL345_REG_POWER_CTL, 0x08U)) return 0U;

    adxl_available = 1U;
    return 1U;
}

uint8_t adxl345_is_available(void)
{
    return adxl_available;
}

uint8_t adxl345_read_vibration_delta(uint16_t *vibration_raw)
{
    int16_t x, y, z;
    uint32_t magnitude_squared;
    uint32_t magnitude;
    uint32_t delta;

    if ((vibration_raw == 0) || !adxl_available) return 0U;
    if (!adxl_read_axes(&x, &y, &z))
    {
        adxl_available = 0U;
        *vibration_raw = 0U;
        return 0U;
    }

    magnitude_squared = (uint32_t)((int32_t)x * (int32_t)x) +
                        (uint32_t)((int32_t)y * (int32_t)y) +
                        (uint32_t)((int32_t)z * (int32_t)z);
    magnitude = integer_sqrt(magnitude_squared);
    delta = (magnitude >= ADXL345_ONE_G_COUNTS) ?
            (magnitude - ADXL345_ONE_G_COUNTS) :
            (ADXL345_ONE_G_COUNTS - magnitude);

    if (delta > 65535UL) delta = 65535UL;
    *vibration_raw = (uint16_t)delta;
    return 1U;
}
