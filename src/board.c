#include <stdio.h>

#include "board.h"
#include "bsp_led.h"
#include "bsp_usart.h"
#include "systick.h"
#include "gd32f4xx.h"

void board_init(void)
{
    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
    systick_config();
    led_init();
    usart0_init(115200U);
}

void board_log_banner(void)
{
    printf("\r\n");
    printf("GD32F470ZGT6 project ready\r\n");
    printf("SYSCLK=%lu Hz\r\n", SystemCoreClock);
    printf("LED=PD7 USART0=PA9/PA10 115200\r\n");
}

void board_delay_ms(uint32_t ms)
{
    delay_1ms(ms);
}
