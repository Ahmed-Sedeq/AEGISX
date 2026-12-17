#ifndef AEGIS_TELEMETRY_H
#define AEGIS_TELEMETRY_H

#include <stdint.h>

typedef struct
{
    int16_t motor_rpm;              /* Signed RPM; negative means reverse. */
    uint16_t temperature_tenths_c;  /* 275 means 27.5 C. */
    uint16_t current_milliamps;
    uint16_t vibration_raw;         /* ADXL345 magnitude deviation from 1 g. */
} telemetry_t;

#endif
