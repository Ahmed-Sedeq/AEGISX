#ifndef AEGIS_SYSTEM_TICK_H
#define AEGIS_SYSTEM_TICK_H

#include <stdint.h>

void system_tick_init(void);
uint8_t system_tick_take_100ms(void);

#endif /* AEGIS_SYSTEM_TICK_H */
