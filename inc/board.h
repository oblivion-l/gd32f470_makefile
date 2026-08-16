#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

void board_init(void);
void board_log_banner(void);
void board_delay_ms(uint32_t ms);

#endif
