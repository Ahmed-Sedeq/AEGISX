#include "project_config.h"
#include "modbus.h"
#include "rs485.h"

#define MB_FC_READ_HOLDING  0x03U
#define MB_FC_READ_INPUT    0x04U
#define MB_FC_WRITE_SINGLE  0x06U

#define MB_HOLDING_COUNT    3U
#define MB_INPUT_COUNT      5U

static uint16_t modbus_crc16(const uint8_t *buf, uint8_t len)
{
    uint16_t crc = 0xFFFFU;
    for (uint8_t i = 0U; i < len; i++) {
        crc ^= buf[i];
        for (uint8_t bit = 0U; bit < 8U; bit++) {
            if (crc & 0x0001U) {
                crc = (crc >> 1) ^ 0xA001U;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

static void send_exception(uint8_t fc, uint8_t code)
{
    uint8_t tx[5];
    tx[0] = MODBUS_SLAVE_ID;
    tx[1] = fc | 0x80U;
    tx[2] = code;
    uint16_t crc = modbus_crc16(tx, 3U);
    tx[3] = (uint8_t)(crc & 0xFFU);
    tx[4] = (uint8_t)(crc >> 8);
    rs485_send(tx, 5U);
}

static uint16_t get_holding(const modbus_regs_t *r, uint16_t idx)
{
    switch (idx) {
        case 0U: return r->motor_cmd;
        case 1U: return r->motor_speed;
        case 2U: return r->fault_reset;
        default: return 0U;
    }
}

static uint16_t get_input(const modbus_regs_t *r, uint16_t idx)
{
    switch (idx) {
        case 0U: return r->rpm;
        case 1U: return r->temp_c_x10;
        case 2U: return r->current_ma;
        case 3U: return r->vibration;
        case 4U: return r->fault_flags;
        default: return 0U;
    }
}

static void handle_read(const modbus_regs_t *regs, const uint8_t *rx, uint8_t fc)
{
    uint16_t start = ((uint16_t)rx[2] << 8) | rx[3];
    uint16_t qty   = ((uint16_t)rx[4] << 8) | rx[5];
    uint16_t max_r = (fc == MB_FC_READ_HOLDING) ? MB_HOLDING_COUNT : MB_INPUT_COUNT;

    if ((qty == 0U) || ((start + qty) > max_r)) {
        send_exception(fc, 0x02U);
        return;
    }

    uint8_t tx[RS485_BUF_SIZE];
    tx[0] = MODBUS_SLAVE_ID;
    tx[1] = fc;
    tx[2] = (uint8_t)(qty * 2U);

    uint8_t pos = 3U;
    for (uint16_t i = 0U; i < qty; i++) {
        uint16_t val = (fc == MB_FC_READ_HOLDING) ? get_holding(regs, start + i)
                                                  : get_input(regs, start + i);
        tx[pos++] = (uint8_t)(val >> 8);
        tx[pos++] = (uint8_t)(val & 0xFFU);
    }

    uint16_t crc = modbus_crc16(tx, pos);
    tx[pos++] = (uint8_t)(crc & 0xFFU);
    tx[pos++] = (uint8_t)(crc >> 8);
    rs485_send(tx, pos);
}

static void handle_write_single(modbus_regs_t *regs, const uint8_t *rx)
{
    uint16_t addr = ((uint16_t)rx[2] << 8) | rx[3];
    uint16_t val  = ((uint16_t)rx[4] << 8) | rx[5];

    if (addr == 0U) {
        if (val > 2U) { send_exception(MB_FC_WRITE_SINGLE, 0x03U); return; }
        regs->motor_cmd = val;
    } else if (addr == 1U) {
        if (val > 255U) { send_exception(MB_FC_WRITE_SINGLE, 0x03U); return; }
        regs->motor_speed = val;
    } else if (addr == 2U) {
        regs->fault_reset = val;
    } else {
        send_exception(MB_FC_WRITE_SINGLE, 0x02U);
        return;
    }

    /* Echo valid 0x06 frame back to master */
    rs485_send(rx, 8U);
}

void modbus_init(void)
{
    rs485_init();
}

void modbus_poll(modbus_regs_t *regs)
{
    uint8_t rx[RS485_BUF_SIZE];
    uint8_t len = rs485_poll_frame(rx, RS485_BUF_SIZE);

    if ((len < 8U) || (rx[0] != MODBUS_SLAVE_ID)) {
        return;
    }

    uint16_t rx_crc   = (uint16_t)rx[len - 2U] | ((uint16_t)rx[len - 1U] << 8);
    uint16_t calc_crc = modbus_crc16(rx, (uint8_t)(len - 2U));
    if (rx_crc != calc_crc) {
        return;
    }

    switch (rx[1]) {
        case MB_FC_READ_HOLDING:
        case MB_FC_READ_INPUT:
            handle_read(regs, rx, rx[1]);
            break;
        case MB_FC_WRITE_SINGLE:
            handle_write_single(regs, rx);
            break;
        default:
            send_exception(rx[1], 0x01U);
            break;
    }
}
