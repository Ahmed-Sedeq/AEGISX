#include "project_config.h"
#include "safety.h"
#include "motor.h"

static uint16_t g_fault_flags = FAULT_NONE;

static void status_led_set(uint8_t on)
{
    if (on) {
        STATUS_LED_PORT |= (1 << STATUS_LED_PIN);
    } else {
        STATUS_LED_PORT &= ~(1 << STATUS_LED_PIN);
    }
}

void safety_init(void)
{
    STATUS_LED_DDR |= (1 << STATUS_LED_PIN);
    status_led_set(0U);
    g_fault_flags = FAULT_NONE;
}

void safety_evaluate(const sensor_data_t *data)
{
    if (data->temp_c_x10 >= SAFETY_TEMP_MAX_X10) {
        g_fault_flags |= FAULT_OVER_TEMP;
    }
    if (data->current_ma >= SAFETY_CURRENT_MAX_MA) {
        g_fault_flags |= FAULT_OVER_CURRENT;
    }
    if (data->vibration >= SAFETY_VIB_MAX) {
        g_fault_flags |= FAULT_OVER_VIB;
    }

    if (g_fault_flags != FAULT_NONE) {
        motor_stop();
        status_led_set(1U);
    } else {
        status_led_set(0U);
    }
}

void safety_clear_faults(void)
{
    g_fault_flags = FAULT_NONE;
    status_led_set(0U);
}

uint16_t safety_get_flags(void)
{
    return g_fault_flags;
}

uint8_t safety_has_fault(void)
{
    return (g_fault_flags != FAULT_NONE) ? 1U : 0U;
}
