#ifndef AEGIS_MOTOR_H
#define AEGIS_MOTOR_H

#include <stdint.h>

void motor_init(void);
void motor_forward(uint8_t pwm);
void motor_reverse(uint8_t pwm);
void motor_stop(void);

#endif /* AEGIS_MOTOR_H */
