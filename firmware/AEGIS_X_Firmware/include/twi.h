#ifndef AEGIS_TWI_H
#define AEGIS_TWI_H

#include <stdint.h>

void twi_init(void);
uint8_t twi_start(uint8_t address_rw);
uint8_t twi_write(uint8_t data);
uint8_t twi_read_ack(uint8_t *data);
uint8_t twi_read_nack(uint8_t *data);
void twi_stop(void);

#endif
