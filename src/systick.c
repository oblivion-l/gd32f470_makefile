#include "gd32f4xx.h"
#include "systick.h"

static volatile uint32_t delay_ticks;

void systick_config(void)
{
    if (SysTick_Config(SystemCoreClock / 1000U)) {
        while (1) {
        }
    }

    NVIC_SetPriority(SysTick_IRQn, 0x00U);
}

void delay_1ms(uint32_t count)
{
    delay_ticks = count;
    while (delay_ticks != 0U) {
    }
}

void delay_decrement(void)
{
    if (delay_ticks != 0U) {
        delay_ticks--;
    }
}
