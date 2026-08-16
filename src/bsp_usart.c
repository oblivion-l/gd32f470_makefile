#include <stdio.h>

#include "bsp_usart.h"

void usart0_init(uint32_t baudrate)
{
    rcu_periph_clock_enable(LOG_TX_GPIO_RCU);
    rcu_periph_clock_enable(LOG_RX_GPIO_RCU);
    rcu_periph_clock_enable(LOG_USART_RCU);

    gpio_af_set(LOG_GPIO_PORT, LOG_GPIO_AF, LOG_TX_PIN);
    gpio_af_set(LOG_GPIO_PORT, LOG_GPIO_AF, LOG_RX_PIN);

    gpio_mode_set(LOG_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, LOG_TX_PIN | LOG_RX_PIN);
    gpio_output_options_set(LOG_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, LOG_TX_PIN | LOG_RX_PIN);

    usart_deinit(LOG_USART);
    usart_baudrate_set(LOG_USART, baudrate);
    usart_word_length_set(LOG_USART, USART_WL_8BIT);
    usart_stop_bit_set(LOG_USART, USART_STB_1BIT);
    usart_parity_config(LOG_USART, USART_PM_NONE);
    usart_receive_config(LOG_USART, USART_RECEIVE_ENABLE);
    usart_transmit_config(LOG_USART, USART_TRANSMIT_ENABLE);
    usart_enable(LOG_USART);
}

void usart0_write_byte(uint8_t byte)
{
    usart_data_transmit(LOG_USART, byte);
    while (RESET == usart_flag_get(LOG_USART, USART_FLAG_TBE)) {
    }
}

int __io_putchar(int ch)
{
    usart0_write_byte((uint8_t)ch);
    return ch;
}
