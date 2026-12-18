
#include "twi.h"
#include <avr/io.h>
#include <util/twi.h>

/*
 * TWI status codes.
 * Fallback definitions for AVR toolchains
 * that do not provide them in util/twi.h.
 */

#ifndef TW_START
#define TW_START       0x08U
#endif

#ifndef TW_REP_START
#define TW_REP_START   0x10U
#endif

#ifndef TW_MT_SLA_ACK
#define TW_MT_SLA_ACK  0x18U
#endif

#ifndef TW_MR_SLA_ACK
#define TW_MR_SLA_ACK  0x40U
#endif

#ifndef TW_MT_DATA_ACK
#define TW_MT_DATA_ACK 0x28U
#endif

#ifndef TW_MR_DATA_ACK
#define TW_MR_DATA_ACK 0x50U
#endif

#ifndef TW_MR_DATA_NACK
#define TW_MR_DATA_NACK 0x58U
#endif

#define TWI_TIMEOUT 60000U


static uint8_t twi_wait_complete(void)
{
    uint16_t timeout = TWI_TIMEOUT;

    while (((TWCR & (1U << TWINT)) == 0U) &&
           (timeout > 0U))
    {
        timeout--;
    }

    return (uint8_t)((TWCR & (1U << TWINT)) != 0U);
}


void twi_init(void)
{
    // Prescaler = 1
    TWSR = 0U;

    // 100 kHz SCL at 16 MHz CPU clock
    TWBR = 72U;

    // Enable TWI peripheral
    TWCR = (1U << TWEN);
}


uint8_t twi_start(uint8_t address_rw)
{
    uint8_t status;

    // Generate START condition
    TWCR = (1U << TWINT) |
           (1U << TWSTA) |
           (1U << TWEN);

    if (!twi_wait_complete())
        return 0U;

    status = (uint8_t)(TWSR & 0xF8U);

    if ((status != TW_START) &&
        (status != TW_REP_START))
        return 0U;

    // Send slave address and read/write bit
    TWDR = address_rw;

    TWCR = (1U << TWINT) |
           (1U << TWEN);

    if (!twi_wait_complete())
        return 0U;

    status = (uint8_t)(TWSR & 0xF8U);

    if ((address_rw & 0x01U) == 0U)
        return (uint8_t)(status == TW_MT_SLA_ACK);

    return (uint8_t)(status == TW_MR_SLA_ACK);
}


uint8_t twi_write(uint8_t data)
{
    TWDR = data;

    TWCR = (1U << TWINT) |
           (1U << TWEN);

    if (!twi_wait_complete())
        return 0U;

    return (uint8_t)((TWSR & 0xF8U) == TW_MT_DATA_ACK);
}


uint8_t twi_read_ack(uint8_t *data)
{
    TWCR = (1U << TWINT) |
           (1U << TWEN) |
           (1U << TWEA);

    if (!twi_wait_complete())
        return 0U;

    if ((TWSR & 0xF8U) != TW_MR_DATA_ACK)
        return 0U;

    if (data != 0)
        *data = TWDR;

    return 1U;
}


uint8_t twi_read_nack(uint8_t *data)
{
    TWCR = (1U << TWINT) |
           (1U << TWEN);

    if (!twi_wait_complete())
        return 0U;

    if ((TWSR & 0xF8U) != TW_MR_DATA_NACK)
        return 0U;

    if (data != 0)
        *data = TWDR;

    return 1U;
}


void twi_stop(void)
{
    uint16_t timeout = TWI_TIMEOUT;

    TWCR = (1U << TWINT) |
           (1U << TWEN) |
           (1U << TWSTO);

    while (((TWCR & (1U << TWSTO)) != 0U) &&
           (timeout > 0U))
    {
        timeout--;
    }
}
