#include "bsp_led.h"

#define LED_SLOW_BLINK_MS  500U
#define LED_FAST_BLINK_MS  100U

/*
 * LED 控制状态。
 *
 * mode：
 *   当前 LED 模式。
 *
 * level：
 *   当前 LED 输出状态。保存它是为了 led_toggle() 不需要再读 GPIO。
 *
 * last_toggle_ms：
 *   上一次翻转 LED 的时间。闪烁模式用它判断是否到了下一次翻转时间。
 */
typedef struct {
    led_mode_t mode;
    uint8_t level;
    uint32_t last_toggle_ms;
} led_ctrl_t;

static led_ctrl_t led_ctrl = {
    .mode = LED_MODE_OFF,
    .level = 0U,
    .last_toggle_ms = 0U,
};

void led_init(void)
{
    rcu_periph_clock_enable(LED_RCU);

    gpio_mode_set(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);
    gpio_output_options_set(LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, LED_PIN);

    /*
     * 初始化后明确进入 OFF 模式。
     * 这样 LED 初始状态确定，不依赖 GPIO 复位默认状态。
     */
    led_set_mode(LED_MODE_OFF);
}

void led_write(uint8_t on)
{
    /*
     * 统一 LED 的物理输出入口。
     * 以后如果硬件改成低电平点亮，只需要改这里，不要到处改业务代码。
     */
    led_ctrl.level = on ? 1U : 0U;

    if (led_ctrl.level) {
        gpio_bit_set(LED_PORT, LED_PIN);
    } else {
        gpio_bit_reset(LED_PORT, LED_PIN);
    }
}

void led_toggle(void)
{
    led_write(!led_ctrl.level);
}

void led_set_mode(led_mode_t mode)
{
    if (mode >= LED_MODE_MAX) {
        mode = LED_MODE_OFF;
    }

    led_ctrl.mode = mode;
    led_ctrl.last_toggle_ms = 0U;

    /*
     * 切换模式时立即给出一个确定输出。
     * OFF：立即灭。
     * ON ：立即亮。
     * 闪烁：先亮，再由 led_task() 按时间翻转。
     */
    if (mode == LED_MODE_OFF) {
        led_write(0U);
    } else if (mode == LED_MODE_ON) {
        led_write(1U);
    } else {
        led_write(1U);
    }
}

void led_next_mode(void)
{
    /*
     * 短按时循环切换：
     * OFF -> ON -> SLOW_BLINK -> FAST_BLINK -> OFF
     */
    led_mode_t next = (led_mode_t)((led_ctrl.mode + 1U) % LED_MODE_MAX);
    led_set_mode(next);
}

led_mode_t led_get_mode(void)
{
    return led_ctrl.mode;
}

void led_task(uint32_t now_ms)
{
    uint32_t interval_ms;

    /*
     * led_task() 是非阻塞任务。
     * 它不能 delay，只能检查“时间是否到了”。
     */
    if (led_ctrl.mode == LED_MODE_SLOW_BLINK) {
        interval_ms = LED_SLOW_BLINK_MS;
    } else if (led_ctrl.mode == LED_MODE_FAST_BLINK) {
        interval_ms = LED_FAST_BLINK_MS;
    } else {
        return;
    }

    /*
     * 用无符号减法判断时间间隔。
     * 即使 now_ms 溢出回到 0，这种写法仍然安全。
     */
    if ((uint32_t)(now_ms - led_ctrl.last_toggle_ms) >= interval_ms) {
        led_ctrl.last_toggle_ms = now_ms;
        led_toggle();
    }
}
