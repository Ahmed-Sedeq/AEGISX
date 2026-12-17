#include "project_config.h"
#include "modbus.h"
#include "rs485.h"
#include <stdint.h>

#define MODBUS_FC_READ_HOLDING 0x03U
#define MODBUS_FC_READ_INPUT   0x04U
#define MODBUS_FC_WRITE_SINGLE 0x06U
#define MODBUS_EXCEPTION_ILLEGAL_FUNCTION 0x01U
#define MODBUS_EXCEPTION_ILLEGAL_ADDRESS  0x02U
#define MODBUS_EXCEPTION_ILLEGAL_VALUE    0x03U

static uint16_t holding_motor_command = 0U;
static uint16_t holding_pwm_speed = 0U;

static uint16_t modbus_crc16(const uint8_t *data, uint8_t length)
{
    uint16_t crc = 0xFFFFU;
    uint8_t index;
    uint8_t bit;
    for (index = 0U; index < length; index++)
    {
        crc ^= data[index];
        for (bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 1U) != 0U) crc = (uint16_t)((crc >> 1) ^ 0xA001U);
            else crc >>= 1;
        }
    }
    return crc;
}

static void send_response(uint8_t *frame, uint8_t length_without_crc)
{
    uint16_t crc = modbus_crc16(frame, length_without_crc);
    frame[length_without_crc] = (uint8_t)(crc & 0xFFU);
    frame[length_without_crc + 1U] = (uint8_t)(crc >> 8);
    rs485_send_frame(frame, (uint8_t)(length_without_crc + 2U));
}

static void send_exception(uint8_t function, uint8_t code)
{
    uint8_t response[5];
    response[0] = MODBUS_SLAVE_ID;
    response[1] = (uint8_t)(function | 0x80U);
    response[2] = code;
    send_response(response, 3U);
}

void modbus_init(void)
{
    holding_motor_command = 0U;
    holding_pwm_speed = 0U;
}

uint16_t modbus_get_motor_command(void)
{
    return holding_motor_command;
}

uint16_t modbus_get_motor_pwm(void)
{
    return holding_pwm_speed;
}

void modbus_poll(const telemetry_t *telemetry, uint8_t fault_flags, uint8_t motor_running)
{
    uint8_t request[MODBUS_RX_BUFFER_SIZE];
    uint8_t length = rs485_receive_frame(request, MODBUS_RX_BUFFER_SIZE);
    uint8_t function;
    uint8_t response[MODBUS_RX_BUFFER_SIZE];
    uint16_t received_crc;
    uint16_t calculated_crc;
    uint16_t start;
    uint16_t quantity;
    uint16_t value;
    uint8_t index;

    if ((length == 0U) || (length < 8U)) return;
    if (request[0] != MODBUS_SLAVE_ID) return;

    received_crc = (uint16_t)request[length - 2U] |
                   ((uint16_t)request[length - 1U] << 8);
    calculated_crc = modbus_crc16(request, (uint8_t)(length - 2U));
    if (received_crc != calculated_crc) return;

    function = request[1];
    start = ((uint16_t)request[2] << 8) | request[3];

    if (function == MODBUS_FC_WRITE_SINGLE)
    {
        if (length != 8U) return;
        value = ((uint16_t)request[4] << 8) | request[5];
        if (start > 1U)
        {
            send_exception(function, MODBUS_EXCEPTION_ILLEGAL_ADDRESS);
            return;
        }
        if ((start == 0U) && (value > 2U))
        {
            send_exception(function, MODBUS_EXCEPTION_ILLEGAL_VALUE);
            return;
        }
        if ((start == 1U) && (value > 255U))
        {
            send_exception(function, MODBUS_EXCEPTION_ILLEGAL_VALUE);
            return;
        }
        if (start == 0U) holding_motor_command = value;
        else holding_pwm_speed = value;

        /* Standard 0x06 response echoes the complete request. */
        for (index = 0U; index < 6U; index++) response[index] = request[index];
        send_response(response, 6U);
        return;
    }

    if ((function == MODBUS_FC_READ_HOLDING) || (function == MODBUS_FC_READ_INPUT))
    {
        uint8_t register_count;
        if (length != 8U) return;
        quantity = ((uint16_t)request[4] << 8) | request[5];
        register_count = (function == MODBUS_FC_READ_HOLDING) ? 2U : 5U;

        if ((quantity == 0U) || (quantity > register_count) ||
            (start >= register_count) || ((start + quantity) > register_count))
        {
            send_exception(function, MODBUS_EXCEPTION_ILLEGAL_ADDRESS);
            return;
        }

        response[0] = MODBUS_SLAVE_ID;
        response[1] = function;
        response[2] = (uint8_t)(quantity * 2U);

        for (index = 0U; index < quantity; index++)
        {
            uint16_t register_value;
            uint16_t address = (uint16_t)(start + index);

            if (function == MODBUS_FC_READ_HOLDING)
            {
                register_value = (address == 0U) ? holding_motor_command : holding_pwm_speed;
            }
            else
            {
                switch (address)
                {
                    case 0U: register_value = (uint16_t)telemetry->motor_rpm; break;
                    case 1U: register_value = telemetry->temperature_tenths_c; break;
                    case 2U: register_value = telemetry->current_milliamps; break;
                    case 3U: register_value = telemetry->vibration_raw; break;
                    default:
                        register_value = (uint16_t)(fault_flags |
                            (motor_running ? AEGIS_STATUS_MOTOR_RUNNING : 0U));
                        break;
                }
            }

            response[3U + (index * 2U)] = (uint8_t)(register_value >> 8);
            response[4U + (index * 2U)] = (uint8_t)(register_value & 0xFFU);
        }
        send_response(response, (uint8_t)(3U + quantity * 2U));
        return;
    }

    send_exception(function, MODBUS_EXCEPTION_ILLEGAL_FUNCTION);
}
