#ifndef BSP_BASIC_TIMER_H
#define BSP_BASIC_TIMER_H

#include "gd32f4xx.h"
#include <stdint.h>

/*
 * TIMER5 配置
 * 本工程把 TIMER5 用作系统毫秒计数器。
 */
#define BSP_TIMER_RCU          RCU_TIMER5
#define BSP_TIMER              TIMER5
#define BSP_TIMER_IRQ          TIMER5_DAC_IRQn
#define BSP_TIMER_IRQHANDLER   TIMER5_DAC_IRQHandler

void basic_timer_config(uint16_t pre, uint16_t per);
uint32_t get_timer5_counter(void);

#endif /* BSP_BASIC_TIMER_H */
