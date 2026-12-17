/* AEGIS X application: motor control, sensor acquisition, protection, and Modbus RTU. */
#include "project_config.h"
#include "motor.h"
#include "sensors.h"
#include "encoder.h"
#include "system_tick.h"
#include "adxl345.h"
#include "rs485.h"
#include "modbus.h"
#include "telemetry.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

static sensor_data_t sensor_values;
static telemetry_t telemetry;
static uint8_t fault_flags = 0U;
static uint8_t overcurrent_samples = 0U;
static uint8_t rpm_window_ticks = 0U;

static void status_led_init(void)
{
    DDRD |= (1U << STATUS_LED_BIT);
    PORTD &= (uint8_t)~(1U << STATUS_LED_BIT);
}

static void safety_monitor(void)
{
    if (sensor_values.temperature_tenths_c >= OVERTEMP_LIMIT_TENTHS_C)
    {
        fault_flags |= AEGIS_FAULT_OVERTEMP;
    }

    if (sensor_values.current_milliamps >= OVERCURRENT_LIMIT_MA)
    {
        if (overcurrent_samples < OVERCURRENT_CONFIRMATION_SAMPLES)
        {
            overcurrent_samples++;
        }
        if (overcurrent_samples >= OVERCURRENT_CONFIRMATION_SAMPLES)
        {
            fault_flags |= AEGIS_FAULT_OVERCURRENT;
        }
    }
    else
    {
        overcurrent_samples = 0U;
    }

#if HIGH_VIBRATION_LIMIT_RAW > 0U
    if (telemetry.vibration_raw >= HIGH_VIBRATION_LIMIT_RAW)
    {
        fault_flags |= AEGIS_FAULT_VIBRATION;
    }
#endif

    /* Faults latch until MCU reset; software protection never replaces hardware cutoff. */
    if (fault_flags != 0U)
    {
        motor_stop();
    }
}

static void apply_motor_command(void)
{
    uint16_t command = modbus_get_motor_command();
    uint16_t pwm = modbus_get_motor_pwm();

    if ((fault_flags != 0U) || (command == 0U) || (pwm == 0U))
    {
        motor_stop();
    }
    else if (command == 1U)
    {
        motor_forward((uint8_t)pwm);
    }
    else if (command == 2U)
    {
        motor_reverse((uint8_t)pwm);
    }
    else
    {
        motor_stop();
    }
}

#if MOTOR_DEMO_MODE
static void motor_demo_update(void)
{
    static uint8_t phase = 0U;
    static uint8_t elapsed = 0U;
    static const uint8_t duration[5] = {20U, 20U, 20U, 20U, 30U};

    if (fault_flags != 0U)
    {
        motor_stop();
        return;
    }

    if (elapsed == 0U)
    {
        switch (phase)
        {
            case 0U: motor_forward(80U);  break;
            case 1U: motor_forward(200U); break;
            case 2U: motor_stop();        break;
            case 3U: motor_reverse(150U); break;
            default: motor_stop();        break;
        }
    }

    elapsed++;
    if (elapsed >= duration[phase])
    {
        elapsed = 0U;
        phase = (uint8_t)((phase + 1U) % 5U);
    }
}
#endif

int main(void)
{
    motor_init();
    motor_stop();
    status_led_init();

    /* Calibrate current sensor only while the motor is stopped. */
    sensors_init();
    encoder_init();
    (void)adxl345_init(); /* Firmware continues if the accelerometer is not found. */
    system_tick_init();
    rs485_init();
    modbus_init();

    telemetry.motor_rpm = 0;
    telemetry.temperature_tenths_c = 0U;
    telemetry.current_milliamps = 0U;
    telemetry.vibration_raw = 0U;

    sei();

    while (1)
    {
        /* Process completed Modbus RTU frames continuously. */
        modbus_poll(&telemetry, fault_flags,
                    (uint8_t)((modbus_get_motor_command() != 0U) &&
                              (modbus_get_motor_pwm() != 0U) &&
                              (fault_flags == 0U)));

        if (system_tick_take_100ms())
        {
            sensors_read(&sensor_values);
            telemetry.temperature_tenths_c = sensor_values.temperature_tenths_c;
            telemetry.current_milliamps = sensor_values.current_milliamps;

            (void)adxl345_read_vibration_delta(&telemetry.vibration_raw);

            rpm_window_ticks++;
            if (rpm_window_ticks >= 10U)
            {
                rpm_window_ticks = 0U;
                encoder_update_rpm();
                telemetry.motor_rpm = encoder_get_signed_rpm();
            }

            safety_monitor();

#if MOTOR_DEMO_MODE
            motor_demo_update();
#else
            apply_motor_command();
#endif

            if ((fault_flags != 0U) ||
                ((modbus_get_motor_command() != 0U) && (modbus_get_motor_pwm() != 0U)))
            {
                PORTD |= (1U << STATUS_LED_BIT);
            }
            else
            {
                PORTD &= (uint8_t)~(1U << STATUS_LED_BIT);
            }
        }
    }
}
