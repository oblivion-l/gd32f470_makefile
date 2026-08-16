#include "bsp_basic_timer.h"
#include "gd32f4xx_timer.h"

/*
 * TIMER5 软件计数器。
 *
 * basic_timer_config(2000 - 1, 100 - 1) 配置后，
 * TIMER5 大约每 1ms 产生一次更新中断。
 *
 * 每进入一次中断，timer5_counter 加 1。
 * 所以 get_timer5_counter() 返回值可以当作“系统运行毫秒数”使用。
 *
 * 注意：
 * 1. 这个变量会在中断中修改，所以必须加 volatile。
 * 2. 主循环只读取它，不要在主循环里随便清零。
 * 3. 判断时间间隔时要使用 now - last 的写法，避免 32 位溢出问题。
 */
static volatile uint32_t timer5_counter = 0U;

void basic_timer_config(uint16_t pre, uint16_t per)
{
    timer_parameter_struct timer_initpara;

    /*
     * 开启 TIMER5 外设时钟。
     * 不开时钟就配置寄存器，写入不会生效。
     */
    rcu_periph_clock_enable(BSP_TIMER_RCU);

    /*
     * 设置定时器时钟预分频来源。
     * 当前注释按 CK_TIMER = 200MHz 理解：
     *
     * 中断频率 = CK_TIMER / pre / per
     *          = 200MHz / 2000 / 100
     *          = 1000Hz
     *
     * 也就是 1ms 进一次 TIMER5 中断。
     */
    rcu_timer_clock_prescaler_config(RCU_TIMER_PSC_MUL4);

    timer_deinit(BSP_TIMER);

    timer_initpara.prescaler = pre - 1U;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = per - 1U;
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0U;

    timer_init(BSP_TIMER, &timer_initpara);

    /*
     * 开启 TIMER5 中断。
     * 中断服务函数是 TIMER5_DAC_IRQHandler，
     * 宏定义在 bsp_basic_timer.h 中。
     */
    nvic_irq_enable(BSP_TIMER_IRQ, 3U, 2U);
    timer_interrupt_enable(BSP_TIMER, TIMER_INT_UP);
    timer_enable(BSP_TIMER);
}

void BSP_TIMER_IRQHANDLER(void)
{
    /*
     * TIMER5 更新中断。
     * 这里只做一件事：清标志，然后计数加 1。
     * 不在中断里翻 LED、不 printf、不做按键业务。
     */
    if (timer_interrupt_flag_get(BSP_TIMER, TIMER_INT_FLAG_UP) == SET) {
        timer_interrupt_flag_clear(BSP_TIMER, TIMER_INT_FLAG_UP);
        timer5_counter++;
    }
}

uint32_t get_timer5_counter(void)
{
    return timer5_counter;
}
