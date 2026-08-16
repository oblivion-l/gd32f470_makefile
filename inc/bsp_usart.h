#ifndef BSP_USART_H
#define BSP_USART_H

#include <stdint.h>
#include "gd32f4xx.h"

#define LOG_USART_RCU     RCU_USART0
#define LOG_USART         USART0
#define LOG_USART_IRQn    USART0_IRQn

#define LOG_TX_GPIO_RCU   RCU_GPIOA
#define LOG_RX_GPIO_RCU   RCU_GPIOA
#define LOG_GPIO_PORT     GPIOA
#define LOG_TX_PIN        GPIO_PIN_9
#define LOG_RX_PIN        GPIO_PIN_10
#define LOG_GPIO_AF       GPIO_AF_7

void usart0_init(uint32_t baudrate);
void usart0_write_byte(uint8_t byte);
int __io_putchar(int ch);

#endif
