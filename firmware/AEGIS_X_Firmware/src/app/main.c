#include "project_config.h"
#include "system_tick.h"
#include "motor.h"
#include "encoder.h"
#include "sensors.h"
#include "safety.h"
#include "modbus.h"
#include <avr/interrupt.h>

#if (APP_DEMO_MODE == 1)
static void run_demo_step(uint32_t now_ms, modbus_regs_t *regs)
{
    static uint32_t step_start_ms = 0UL;
    static uint8_t  step          = 0U;
    static const uint16_t durations[5] = { 2000U, 2000U, 2000U, 2000U, 3000U };

    if ((now_ms - step_start_ms) >= durations[step]) {
        step_start_ms = now_ms;
        step = (uint8_t)((step + 1U) % 5U);
    }

    switch (step) {
        case 0U: regs->motor_cmd = MOTOR_CMD_FORWARD; regs->motor_speed = 80U;  break;
        case 1U: regs->motor_cmd = MOTOR_CMD_FORWARD; regs->motor_speed = 200U; break;
        case 2U: regs->motor_cmd = MOTOR_CMD_STOP;    regs->motor_speed = 0U;   break;
        case 3U: regs->motor_cmd = MOTOR_CMD_REVERSE; regs->motor_speed = 150U; break;
        default: regs->motor_cmd = MOTOR_CMD_STOP;    regs->motor_speed = 0U;   break;
    }
}
#endif

int main(void)
{
    modbus_regs_t regs = {0};
    sensor_data_t sens = {0};
    uint32_t last_sensor_ms = 0UL;

    motor_init();
    system_tick_init();
    encoder_init();
    sensors_init();
    safety_init();
    modbus_init();

    sei();

    while (1) {
        uint32_t now = system_tick_ms();

        modbus_poll(&regs);
        encoder_update(now);

        if ((now - last_sensor_ms) >= SENSOR_UPDATE_MS) {
            last_sensor_ms = now;
            sensors_update(&sens);
            safety_evaluate(&sens);

            regs.rpm         = encoder_get_rpm();
            regs.temp_c_x10  = sens.temp_c_x10;
            regs.current_ma  = sens.current_ma;
            regs.vibration   = sens.vibration;
            regs.fault_flags = safety_get_flags();
        }

        if (regs.fault_reset == 1U) {
            safety_clear_faults();
            regs.fault_reset = 0U;
            regs.motor_cmd   = MOTOR_CMD_STOP;
            regs.motor_speed = 0U;
        }

#if (APP_DEMO_MODE == 1)
        run_demo_step(now, &regs);
#endif

        if (safety_has_fault()) {
            motor_stop();
            regs.motor_cmd   = MOTOR_CMD_STOP;
            regs.motor_speed = 0U;
        } else {
            motor_apply((motor_cmd_t)regs.motor_cmd, (uint8_t)regs.motor_speed);
        }
    }
}
