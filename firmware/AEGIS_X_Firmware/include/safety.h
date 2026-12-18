#ifndef SAFETY_H
#define SAFETY_H

#include <stdint.h>
#include "sensors.h"

#define FAULT_NONE          0x0000U
#define FAULT_OVER_TEMP     (1U << 0)
#define FAULT_OVER_CURRENT  (1U << 1)
#define FAULT_OVER_VIB      (1U << 2)

void safety_init(void);
void safety_evaluate(const sensor_data_t *data);
void safety_clear_faults(void);
uint16_t safety_get_flags(void);
uint8_t safety_has_fault(void);

#endif /* SAFETY_H */
