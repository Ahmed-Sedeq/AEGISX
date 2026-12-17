#ifndef AEGIS_ADXL345_H
#define AEGIS_ADXL345_H

#include <stdint.h>

uint8_t adxl345_init(void);
uint8_t adxl345_is_available(void);
uint8_t adxl345_read_vibration_delta(uint16_t *vibration_raw);

#endif
