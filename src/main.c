#include "board.h"
#include "bsp_basic_timer.h"
#include "bsp_key.h"
#include "bsp_led.h"

int main(void)
{
    /*
     * board_init()
     * 初始化板级公共资源：
     * 1. 中断优先级分组；
     * 2. SysTick；
     * 3. LED GPIO；
     * 4. USART0。
     */
    board_init();

    board_log_banner();

    /*
     * 初始化按键 GPIO。
     * 当前按键 PA0，按下为高电平。
     */
    bsp_key_init();

    /*
     * TIMER5 保持不动，作为本框架的时间基准。
     *
     * 当前配置大致含义：
     * 定时器时钟约 200MHz；
     * prescaler = 2000 - 1；
     * period    = 100  - 1；
     * 中断频率约为 200MHz / 2000 / 100 = 1000Hz。
     *
     * 所以 TIMER5 中断大约每 1ms 进入一次，
     * 中断里 timer5_counter++，
     * 主循环通过 get_timer5_counter() 得到 now_ms。
     */
    basic_timer_config(2000U - 1U, 100U - 1U);

    while (1) {
        /*
         * now_ms 是整个主循环统一使用的当前时间。
         * 按键消抖和 LED 闪烁都使用同一个时间基准。
         */
        uint32_t now_ms = get_timer5_counter();

        /*
         * 第一步：按键任务。
         * 它只做三件事：
         * 1. 读取 PA0 原始电平；
         * 2. 做 20ms 消抖；
         * 3. 在松开时生成短按/长按事件。
         *
         * 它不会直接操作 LED。
         */
        bsp_key_task(now_ms);

        /*
         * 第二步：读取按键事件。
         * bsp_key_get_event() 读取后会自动清除事件，
         * 所以同一次按键不会被重复处理。
         */
        key_event_t key_event = bsp_key_get_event();

        if (key_event == KEY_EVENT_SHORT) {
            /*
             * 短按：切换到下一个 LED 模式。
             */
            led_next_mode();
        } else if (key_event == KEY_EVENT_LONG) {
            /*
             * 长按：直接关闭 LED。
             */
            led_set_mode(LED_MODE_OFF);
        }

        /*
         * 第三步：LED 任务。
         * OFF/ON 模式下它基本不做事；
         * 闪烁模式下，它根据 now_ms 判断是否到了翻转时间。
         *
         * 这里不能用 delay，否则主循环会被堵住，按键扫描就不及时。
         */
        led_task(now_ms);
    }
}
