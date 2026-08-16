#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "gd32f4xx.h"
#include <stdint.h>

/*
 * 按键硬件说明
 * 1. 当前按键连接在 PA0。
 * 2. 你已经确认“按下按键为高电平”，所以软件统一规定：
 *    KEY_PRESS   = 1，表示按下；
 *    KEY_RELEASE = 0，表示松开。
 * 3. 因为按下为高电平，松开时引脚必须有稳定低电平。
 *    如果外部电路没有下拉电阻，GPIO 必须配置为内部下拉输入。
 */
#define KEY_PORT        GPIOA
#define KEY_PIN         GPIO_PIN_0
#define KEY_CLOCK       RCU_GPIOA

#define KEY_PRESS       1U
#define KEY_RELEASE     0U

/*
 * 按键事件
 * 主循环不要直接根据 GPIO 电平控制 LED，而应该读取“事件”。
 *
 * KEY_EVENT_NONE  ：没有新事件。
 * KEY_EVENT_SHORT ：完成一次短按，当前设计是在“松开时”产生。
 * KEY_EVENT_LONG  ：完成一次长按，当前设计是在“松开时”产生。
 */
typedef enum {
    KEY_EVENT_NONE = 0,
    KEY_EVENT_SHORT,
    KEY_EVENT_LONG,
} key_event_t;

/*
 * key_t 保存一个按键的完整状态。
 *
 * raw：
 *   最近一次读取到的原始状态，已经被转换成 KEY_PRESS/KEY_RELEASE。
 *
 * stable：
 *   消抖完成后的稳定状态。业务逻辑只应该相信 stable，不应该相信 raw。
 *
 * last_raw：
 *   上一次原始状态。用于判断原始电平是否发生变化。
 *
 * change_time：
 *   原始状态发生变化的时间点。只有状态保持超过消抖时间，才更新 stable。
 *
 * press_time：
 *   stable 确认为 KEY_PRESS 的时间点。松开时用 now - press_time 判断长短按。
 *
 * debouncing：
 *   表示当前是否处于消抖等待阶段。
 *
 * pressed：
 *   表示已经确认进入“按下阶段”。只有 pressed 为 1，松开时才会产生事件。
 *
 * event：
 *   等待主循环读取的事件。读取后会清零，避免同一次按键重复触发。
 */
typedef struct {
    uint8_t raw;
    uint8_t stable;
    uint8_t last_raw;
    uint32_t change_time;
    uint32_t press_time;
    uint8_t debouncing;
    uint8_t pressed;
    key_event_t event;
} key_t;

void bsp_key_init(void);
void bsp_key_task(uint32_t now_ms);
key_event_t bsp_key_get_event(void);
uint8_t bsp_key_get_stable(void);

#endif /* __BSP_KEY_H */
