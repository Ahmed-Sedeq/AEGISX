#ifndef MODBUS_H
#define MODBUS_H

#include <stdint.h>

typedef struct {
    /* Holding Registers (PC read/write) */
    uint16_t motor_cmd;     /* Reg 0: 0=Stop, 1=Fwd, 2=Rev */
    uint16_t motor_speed;   /* Reg 1: 0..255 */
    uint16_t fault_reset;   /* Reg 2: write 1 to clear latched faults */

    /* Input Registers (PC read-only telemetry) */
    uint16_t rpm;           /* Reg 0 */
    uint16_t temp_c_x10;    /* Reg 1 */
    uint16_t current_ma;    /* Reg 2 */
    uint16_t vibration;     /* Reg 3 */
    uint16_t fault_flags;   /* Reg 4 */
} modbus_regs_t;

void modbus_init(void);
void modbus_poll(modbus_regs_t *regs);

#endif /* MODBUS_H */
