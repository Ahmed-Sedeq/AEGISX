#ifndef ADXL345_H
#define ADXL345_H

#include <stdint.h>

uint8_t adxl345_init(void);
uint8_t adxl345_is_ready(void);
uint16_t adxl345_read_vibration(void);

#endif /* ADXL345_H */
