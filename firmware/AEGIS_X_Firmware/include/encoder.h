#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

void encoder_init(void);
void encoder_update(uint32_t now_ms);
uint16_t encoder_get_rpm(void);
int8_t encoder_get_direction(void);

#endif /* ENCODER_H */
