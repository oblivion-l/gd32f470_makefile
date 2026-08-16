#ifndef BSP_LED_H
#define BSP_LED_H

#include "gd32f4xx.h"
#include <stdint.h>

/*
 * LED 硬件连接
 * 当前工程使用 PD7 控制 LED。
 * led_write(1) 输出高电平点亮 LED；
 * led_write(0) 输出低电平熄灭 LED。
 */
#define LED_RCU   RCU_GPIOD
#define LED_PORT  GPIOD
#define LED_PIN   GPIO_PIN_7

/*
 * LED 模式
 * OFF        ：常灭
 * ON         ：常亮
 * SLOW_BLINK ：慢闪，默认 500ms 翻转一次
 * FAST_BLINK ：快闪，默认 100ms 翻转一次
 */
typedef enum {
    LED_MODE_OFF = 0,
    LED_MODE_ON,
    LED_MODE_SLOW_BLINK,
    LED_MODE_FAST_BLINK,
    LED_MODE_MAX,
} led_mode_t;

void led_init(void);
void led_write(uint8_t on);
void led_toggle(void);
void led_set_mode(led_mode_t mode);
void led_next_mode(void);
led_mode_t led_get_mode(void);
void led_task(uint32_t now_ms);

#endif /* BSP_LED_H */
