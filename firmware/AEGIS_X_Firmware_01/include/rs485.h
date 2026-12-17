#ifndef AEGIS_RS485_H
#define AEGIS_RS485_H

#include <stdint.h>

void rs485_init(void);
uint8_t rs485_receive_frame(uint8_t *destination, uint8_t capacity);
void rs485_send_frame(const uint8_t *data, uint8_t length);

#endif
