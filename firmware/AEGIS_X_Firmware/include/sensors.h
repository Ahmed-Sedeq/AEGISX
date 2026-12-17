#ifndef AEGIS_SENSORS_H
#define AEGIS_SENSORS_H

#include <stdint.h>

typedef struct
{
    uint16_t temperature_adc;
    uint16_t current_adc;
    uint16_t temperature_tenths_c;
    uint16_t current_milliamps;
} sensor_data_t;

void sensors_init(void);
void sensors_read(sensor_data_t *data);

#endif /* AEGIS_SENSORS_H */
