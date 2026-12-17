/*
 * AEGIS X - Firmware application
 * Target: ATmega32A, 16 MHz, AVR-GCC / Microchip Studio
 * Milestone 1: L298 motor PWM and direction control
 * Milestone 2: encoder RPM, LM35, ACS712 and local software shutdown
 *
 * This source is shared by both nodes. Select NODE_ID in project_config.h.
 */

#include "project_config.h"
#include "motor.h"
#include "sensors.h"
#include "encoder.h"
#include "system_tick.h"
#include <avr/interrupt.h>
#include <stdint.h>

#define FAULT_OVERTEMPERATURE  (1U << 0)
#define FAULT_OVERCURRENT      (1U << 1)

static sensor_data_t latest_sensors;
static volatile uint8_t fault_flags = 0U;
static uint8_t overcurrent_sample_count = 0U;
static uint8_t rpm_tick_divider = 0U;

static void safety_monitor(const sensor_data_t *data)
{
    /* Over-temperature latches immediately at the configured threshold. */
    if (data->temperature_tenths_c >= OVERTEMP_LIMIT_TENTHS_C)
    {
        fault_flags |= FAULT_OVERTEMPERATURE;
    }

    /* Require consecutive over-current samples to reject brief spikes. */
    if (data->current_milliamps >= OVERCURRENT_LIMIT_MA)
    {
        if (overcurrent_sample_count < OVERCURRENT_CONFIRMATION_SAMPLES)
        {
            overcurrent_sample_count++;
        }

        if (overcurrent_sample_count >= OVERCURRENT_CONFIRMATION_SAMPLES)
        {
            fault_flags |= FAULT_OVERCURRENT;
        }
    }
    else
    {
        overcurrent_sample_count = 0U;
    }

    /* A fault is latched until reset; never re-enable the motor automatically. */
    if (fault_flags != 0U)
    {
        motor_stop();
    }
}

#if MOTOR_DEMO_MODE
static void motor_demo_update(void)
{
    static uint8_t phase = 0U;
    static uint8_t elapsed_ticks = 0U;
    static const uint8_t phase_duration_ticks[5] = {20U, 20U, 20U, 20U, 30U};

    if (fault_flags != 0U)
    {
        motor_stop();
        return;
    }

    if (elapsed_ticks == 0U)
    {
        switch (phase)
        {
            case 0U: motor_forward(80U);  break; /* Forward, lower PWM. */
            case 1U: motor_forward(200U); break; /* Forward, higher PWM. */
            case 2U: motor_stop();        break;
            case 3U: motor_reverse(150U); break;
            default: motor_stop();        break;
        }
    }

    elapsed_ticks++;
    if (elapsed_ticks >= phase_duration_ticks[phase])
    {
        elapsed_ticks = 0U;
        phase = (uint8_t)((phase + 1U) % 5U);
    }
}
#endif

int main(void)
{
    motor_init();
    motor_stop(); /* Ensure the motor is not commanded during sensor calibration. */

    sensors_init();
    encoder_init();
    system_tick_init();

    sei(); /* Enable global interrupts after all peripherals are configured. */

    while (1)
    {
        if (system_tick_take_100ms())
        {
            /* Sample sensors and evaluate local protection every 100 ms. */
            sensors_read(&latest_sensors);
            safety_monitor(&latest_sensors);

            /* Ten 100 ms ticks make one nominal one-second RPM window. */
            rpm_tick_divider++;
            if (rpm_tick_divider >= SYSTEM_TICK_HZ)
            {
                rpm_tick_divider = 0U;
                encoder_update_rpm();
            }

#if MOTOR_DEMO_MODE
            /* Optional automatic sequence for supervised Proteus/bench tests. */
            motor_demo_update();
#endif
        }
    }
}
