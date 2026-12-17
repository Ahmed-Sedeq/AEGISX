#ifndef AEGIS_ENCODER_H
#define AEGIS_ENCODER_H

#include <stdint.h>

void encoder_init(void);
void encoder_update_rpm(void);
int16_t encoder_get_signed_rpm(void);

#endif /* AEGIS_ENCODER_H */
