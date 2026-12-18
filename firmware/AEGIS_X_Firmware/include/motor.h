#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

typedef enum {
    MOTOR_CMD_STOP    = 0,
    MOTOR_CMD_FORWARD = 1,
    MOTOR_CMD_REVERSE = 2
} motor_cmd_t;

void motor_init(void);
void motor_forward(uint8_t speed);
void motor_reverse(uint8_t speed);
void motor_stop(void);
void motor_apply(motor_cmd_t cmd, uint8_t speed);

#endif /* MOTOR_H */
