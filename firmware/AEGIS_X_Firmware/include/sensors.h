#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>

typedef struct {
    uint16_t temp_c_x10;   /* Tenths of deg C (255 = 25.5 C) */
    uint16_t current_ma;   /* Milliamps */
    uint16_t vibration;    /* ADXL345 delta magnitude */
} sensor_data_t;

void sensors_init(void);
void sensors_update(sensor_data_t *out);

#endif /* SENSORS_H */
