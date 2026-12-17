#ifndef AEGIS_MODBUS_H
#define AEGIS_MODBUS_H

#include <stdint.h>
#include "telemetry.h"

#define AEGIS_FAULT_OVERTEMP   (1U << 0)
#define AEGIS_FAULT_OVERCURRENT (1U << 1)
#define AEGIS_FAULT_VIBRATION  (1U << 2)
#define AEGIS_STATUS_MOTOR_RUNNING (1U << 3)

void modbus_init(void);
void modbus_poll(const telemetry_t *telemetry, uint8_t fault_flags, uint8_t motor_running);
uint16_t modbus_get_motor_command(void);
uint16_t modbus_get_motor_pwm(void);

#endif
