#include "project_config.h"
#include "i2c.h"

static uint8_t i2c_wait_int(void)
{
    uint16_t timeout = I2C_TIMEOUT_LIMIT;
    while (!(TWCR & (1 << TWINT))) {
        if (--timeout == 0U) {
            return 0U;
        }
    }
    return 1U;
}

void i2c_init(void)
{
    /* 100 kHz SCL at F_CPU = 16 MHz: 16M / (16 + 2 * 72 * 1) */
    TWSR = 0x00U;
    TWBR = 72U;
    TWCR = (1 << TWEN);
}

uint8_t i2c_start(uint8_t addr_rw)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!i2c_wait_int()) {
        return 0U;
    }

    uint8_t status = TWSR & 0xF8U;
    if ((status != 0x08U) && (status != 0x10U)) {
        return 0U;
    }

    TWDR = addr_rw;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!i2c_wait_int()) {
        return 0U;
    }

    status = TWSR & 0xF8U;
    return ((status == 0x18U) || (status == 0x40U)) ? 1U : 0U;
}

void i2c_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

uint8_t i2c_write(uint8_t data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!i2c_wait_int()) {
        return 0U;
    }
    return ((TWSR & 0xF8U) == 0x28U) ? 1U : 0U;
}

uint8_t i2c_read_ack(uint8_t *out)
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    if (!i2c_wait_int()) {
        return 0U;
    }
    *out = TWDR;
    return 1U;
}

uint8_t i2c_read_nack(uint8_t *out)
{
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!i2c_wait_int()) {
        return 0U;
    }
    *out = TWDR;
    return 1U;
}
