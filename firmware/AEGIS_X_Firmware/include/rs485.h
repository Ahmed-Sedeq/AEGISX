#ifndef RS485_H
#define RS485_H

#include <stdint.h>

#define RS485_BUF_SIZE 32U

void rs485_init(void);
void rs485_send(const uint8_t *data, uint8_t len);
uint8_t rs485_poll_frame(uint8_t *out_buf, uint8_t max_len);

#endif /* RS485_H */
