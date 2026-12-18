#include "project_config.h"
#include "adxl345.h"
#include "i2c.h"

#define ADXL_REG_DEVID       0x00U
#define ADXL_REG_POWER_CTL   0x2DU
#define ADXL_REG_DATA_FORMAT 0x31U
#define ADXL_REG_DATAX0      0x32U
#define ADXL_DEVID_EXPECTED  0xE5U

static uint8_t g_ready = 0U;
static int16_t g_prev_x = 0;
static int16_t g_prev_y = 0;
static int16_t g_prev_z = 0;

static uint8_t adxl_write_reg(uint8_t reg, uint8_t val)
{
    uint8_t ok = i2c_start((uint8_t)(ADXL345_I2C_ADDR << 1)) &&
                 i2c_write(reg) &&
                 i2c_write(val);
    i2c_stop();
    return ok;
}

static uint8_t adxl_read_bytes(uint8_t start_reg, uint8_t *buf, uint8_t len)
{
    if (!i2c_start((uint8_t)(ADXL345_I2C_ADDR << 1)) || !i2c_write(start_reg)) {
        i2c_stop();
        return 0U;
    }

    if (!i2c_start((uint8_t)((ADXL345_I2C_ADDR << 1) | 0x01U))) {
        i2c_stop();
        return 0U;
    }

    for (uint8_t i = 0; i < len; i++) {
        uint8_t ok = (i + 1U < len) ? i2c_read_ack(&buf[i]) : i2c_read_nack(&buf[i]);
        if (!ok) {
            i2c_stop();
            return 0U;
        }
    }

    i2c_stop();
    return 1U;
}

static uint16_t abs_diff(int16_t a, int16_t b)
{
    int32_t d = (int32_t)a - (int32_t)b;
    return (uint16_t)((d < 0) ? -d : d);
}

uint8_t adxl345_init(void)
{
    uint8_t devid = 0U;
    if (!adxl_read_bytes(ADXL_REG_DEVID, &devid, 1U) || (devid != ADXL_DEVID_EXPECTED)) {
        g_ready = 0U;
        return 0U;
    }

    /* Full resolution +/-2g, measurement mode */
    if (!adxl_write_reg(ADXL_REG_DATA_FORMAT, 0x08U) ||
        !adxl_write_reg(ADXL_REG_POWER_CTL, 0x08U)) {
        g_ready = 0U;
        return 0U;
    }

    g_ready = 1U;
    return 1U;
}

uint8_t adxl345_is_ready(void)
{
    return g_ready;
}

uint16_t adxl345_read_vibration(void)
{
    if (!g_ready) {
        return 0U;
    }

    uint8_t raw[6];
    if (!adxl_read_bytes(ADXL_REG_DATAX0, raw, 6U)) {
        return 0U;
    }

    int16_t x = (int16_t)((uint16_t)raw[0] | ((uint16_t)raw[1] << 8));
    int16_t y = (int16_t)((uint16_t)raw[2] | ((uint16_t)raw[3] << 8));
    int16_t z = (int16_t)((uint16_t)raw[4] | ((uint16_t)raw[5] << 8));

    uint32_t delta = (uint32_t)abs_diff(x, g_prev_x) +
                     (uint32_t)abs_diff(y, g_prev_y) +
                     (uint32_t)abs_diff(z, g_prev_z);

    g_prev_x = x;
    g_prev_y = y;
    g_prev_z = z;

    return (delta > 65535UL) ? 65535U : (uint16_t)delta;
}
