#include "bsp_key.h"

/*
 * 按键消抖时间。
 * 机械按键按下/松开时会抖动，GPIO 可能在 0/1 之间跳几次。
 * 这里要求原始状态连续保持 20ms，才认为是真正稳定的状态。
 */
#define KEY_DEBOUNCE_MS     20U

/*
 * 长按判断时间。
 * 从“确认按下”开始计时，到“确认松开”结束。
 * 按住时间 >= 1000ms，认为是长按；否则认为是短按。
 */
#define KEY_LONG_PRESS_MS   1000U

static key_t key1;

static void key_state_init(key_t *key, uint8_t init_state)
{
    key->raw = init_state;
    key->stable = init_state;
    key->last_raw = init_state;
    key->change_time = 0U;
    key->press_time = 0U;
    key->debouncing = 0U;
    key->pressed = 0U;
    key->event = KEY_EVENT_NONE;
}

static uint8_t key_read_raw_state(void)
{
    /*
     * gpio_input_bit_get() 读取的是物理 GPIO 电平。
     * 你的板子按下为高电平，所以：
     *   GPIO = SET   -> KEY_PRESS
     *   GPIO = RESET -> KEY_RELEASE
     */
    if (gpio_input_bit_get(KEY_PORT, KEY_PIN) == SET) {
        return KEY_PRESS;
    }

    return KEY_RELEASE;
}

void bsp_key_init(void)
{
    rcu_periph_clock_enable(KEY_CLOCK);

    /*
     * 按下为高电平，所以松开时需要稳定低电平。
     * 使用内部下拉可以避免按键松开时 PA0 悬空乱跳。
     * 如果你的硬件已经外接了下拉电阻，这里使用内部下拉也不会影响基本逻辑。
     */
    gpio_mode_set(KEY_PORT, GPIO_MODE_INPUT, GPIO_PUPD_PULLDOWN, KEY_PIN);

    key_state_init(&key1, KEY_RELEASE);
}

void bsp_key_task(uint32_t now_ms)
{
    uint8_t new_raw = key_read_raw_state();

    key1.raw = new_raw;

    /*
     * 第一步：发现原始电平变化。
     * 注意：这里不能马上认为按键真的变化，因为可能只是机械抖动。
     * 所以这里只记录变化时间，并进入消抖阶段。
     */
    if (new_raw != key1.last_raw) {
        key1.last_raw = new_raw;
        key1.change_time = now_ms;
        key1.debouncing = 1U;
        return;
    }

    /*
     * 第二步：如果正在消抖，并且原始状态已经保持足够久，
     * 就认为这个状态稳定了。
     *
     * 使用 (uint32_t)(now_ms - key1.change_time) 比较时间，
     * 是为了 timer5_counter 溢出后仍然能正确工作。
     */
    if (key1.debouncing &&
        ((uint32_t)(now_ms - key1.change_time) >= KEY_DEBOUNCE_MS)) {

        key1.debouncing = 0U;

        /*
         * 只有 stable 真的发生变化，才继续处理边沿。
         * 如果 stable 没变，说明只是抖动后又回到了原状态。
         */
        if (key1.stable != new_raw) {
            key1.stable = new_raw;

            if (key1.stable == KEY_PRESS) {
                /*
                 * 稳定状态从松开变成按下。
                 * 这里只记录按下时间，不产生事件。
                 * 事件统一放到“松开时”产生，这样一次按键只触发一次。
                 */
                key1.pressed = 1U;
                key1.press_time = now_ms;
            } else {
                /*
                 * 稳定状态从按下变成松开。
                 * 如果之前确实确认过按下，就根据按住时间产生短按或长按事件。
                 */
                if (key1.pressed) {
                    key1.pressed = 0U;

                    if ((uint32_t)(now_ms - key1.press_time) >= KEY_LONG_PRESS_MS) {
                        key1.event = KEY_EVENT_LONG;
                    } else {
                        key1.event = KEY_EVENT_SHORT;
                    }
                }
            }
        }
    }
}

key_event_t bsp_key_get_event(void)
{
    key_event_t event = key1.event;

    /*
     * 事件只允许被消费一次。
     * main() 读取到事件后，这里立即清空，避免同一次短按/长按重复触发。
     */
    key1.event = KEY_EVENT_NONE;

    return event;
}

uint8_t bsp_key_get_stable(void)
{
    /*
     * 这个接口主要用于调试观察当前稳定按键状态。
     * 一般业务逻辑建议使用 bsp_key_get_event()。
     */
    return key1.stable;
}
