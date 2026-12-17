#ifndef AEGIS_SYSTEM_TICK_H
#define AEGIS_SYSTEM_TICK_H

#include <stdint.h>

void system_tick_init(void);
uint8_t system_tick_take_100ms(void);
uint32_t system_tick_get_ms(void);
uint32_t system_tick_get_ms_from_isr(void);

#endif
