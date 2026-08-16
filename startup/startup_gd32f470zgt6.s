.syntax unified
.cpu cortex-m4
.fpu fpv4-sp-d16
.thumb

.global g_pfnVectors
.global Default_Handler

/* Linker symbols */
.word _sidata
.word _sdata
.word _edata
.word _sbss
.word _ebss
.word _estack

.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
  ldr   sp, =_estack
  ldr   r0, =_sidata
  ldr   r1, =_sdata
  ldr   r2, =_edata
1:
  cmp   r1, r2
  bcc   2f
  b     3f
2:
  ldr   r3, [r0], #4
  str   r3, [r1], #4
  b     1b
3:
  ldr   r0, =_sbss
  ldr   r1, =_ebss
  movs  r2, #0
4:
  cmp   r0, r1
  bcc   5f
  b     6f
5:
  str   r2, [r0], #4
  b     4b
6:
  bl    SystemInit
  bl    __libc_init_array
  bl    main
  b     .

.size Reset_Handler, .-Reset_Handler

.section .text.Default_Handler,"ax",%progbits
.type Default_Handler, %function
Default_Handler:
  b .
.size Default_Handler, .-Default_Handler

.macro def_irq handler
  .weak \handler
  .set \handler, Default_Handler
.endm

def_irq NMI_Handler
def_irq HardFault_Handler
def_irq MemManage_Handler
def_irq BusFault_Handler
def_irq UsageFault_Handler
def_irq SVC_Handler
def_irq DebugMon_Handler
def_irq PendSV_Handler
def_irq SysTick_Handler
def_irq WWDGT_IRQHandler
def_irq LVD_IRQHandler
def_irq TAMPER_STAMP_IRQHandler
def_irq RTC_WKUP_IRQHandler
def_irq FMC_IRQHandler
def_irq RCU_CTC_IRQHandler
def_irq EXTI0_IRQHandler
def_irq EXTI1_IRQHandler
def_irq EXTI2_IRQHandler
def_irq EXTI3_IRQHandler
def_irq EXTI4_IRQHandler
def_irq DMA0_Channel0_IRQHandler
def_irq DMA0_Channel1_IRQHandler
def_irq DMA0_Channel2_IRQHandler
def_irq DMA0_Channel3_IRQHandler
def_irq DMA0_Channel4_IRQHandler
def_irq DMA0_Channel5_IRQHandler
def_irq DMA0_Channel6_IRQHandler
def_irq ADC_IRQHandler
def_irq CAN0_TX_IRQHandler
def_irq CAN0_RX0_IRQHandler
def_irq CAN0_RX1_IRQHandler
def_irq CAN0_EWMC_IRQHandler
def_irq EXTI5_9_IRQHandler
def_irq TIMER0_BRK_TIMER8_IRQHandler
def_irq TIMER0_UP_TIMER9_IRQHandler
def_irq TIMER0_TRG_CMT_TIMER10_IRQHandler
def_irq TIMER0_Channel_IRQHandler
def_irq TIMER1_IRQHandler
def_irq TIMER2_IRQHandler
def_irq TIMER3_IRQHandler
def_irq I2C0_EV_IRQHandler
def_irq I2C0_ER_IRQHandler
def_irq I2C1_EV_IRQHandler
def_irq I2C1_ER_IRQHandler
def_irq SPI0_IRQHandler
def_irq SPI1_IRQHandler
def_irq USART0_IRQHandler
def_irq USART1_IRQHandler
def_irq USART2_IRQHandler
def_irq EXTI10_15_IRQHandler
def_irq RTC_Alarm_IRQHandler
def_irq USBFS_WKUP_IRQHandler
def_irq TIMER7_BRK_TIMER11_IRQHandler
def_irq TIMER7_UP_TIMER12_IRQHandler
def_irq TIMER7_TRG_CMT_TIMER13_IRQHandler
def_irq TIMER7_Channel_IRQHandler
def_irq DMA0_Channel7_IRQHandler
def_irq EXMC_IRQHandler
def_irq SDIO_IRQHandler
def_irq TIMER4_IRQHandler
def_irq SPI2_IRQHandler
def_irq UART3_IRQHandler
def_irq UART4_IRQHandler
def_irq TIMER5_DAC_IRQHandler
def_irq TIMER6_IRQHandler
def_irq DMA1_Channel0_IRQHandler
def_irq DMA1_Channel1_IRQHandler
def_irq DMA1_Channel2_IRQHandler
def_irq DMA1_Channel3_IRQHandler
def_irq DMA1_Channel4_IRQHandler
def_irq ENET_IRQHandler
def_irq ENET_WKUP_IRQHandler
def_irq CAN1_TX_IRQHandler
def_irq CAN1_RX0_IRQHandler
def_irq CAN1_RX1_IRQHandler
def_irq CAN1_EWMC_IRQHandler
def_irq USBFS_IRQHandler
def_irq DMA1_Channel5_IRQHandler
def_irq DMA1_Channel6_IRQHandler
def_irq DMA1_Channel7_IRQHandler
def_irq USART5_IRQHandler
def_irq I2C2_EV_IRQHandler
def_irq I2C2_ER_IRQHandler
def_irq USBHS_EP1_Out_IRQHandler
def_irq USBHS_EP1_In_IRQHandler
def_irq USBHS_WKUP_IRQHandler
def_irq USBHS_IRQHandler
def_irq DCI_IRQHandler
def_irq TRNG_IRQHandler
def_irq FPU_IRQHandler
def_irq UART6_IRQHandler
def_irq UART7_IRQHandler
def_irq SPI3_IRQHandler
def_irq SPI4_IRQHandler
def_irq SPI5_IRQHandler
def_irq TLI_IRQHandler
def_irq TLI_ER_IRQHandler
def_irq IPA_IRQHandler

.section .isr_vector,"a",%progbits
.type g_pfnVectors, %object
g_pfnVectors:
  .word _estack
  .word Reset_Handler
  .word NMI_Handler
  .word HardFault_Handler
  .word MemManage_Handler
  .word BusFault_Handler
  .word UsageFault_Handler
  .word 0
  .word 0
  .word 0
  .word 0
  .word SVC_Handler
  .word DebugMon_Handler
  .word 0
  .word PendSV_Handler
  .word SysTick_Handler
  .word WWDGT_IRQHandler
  .word LVD_IRQHandler
  .word TAMPER_STAMP_IRQHandler
  .word RTC_WKUP_IRQHandler
  .word FMC_IRQHandler
  .word RCU_CTC_IRQHandler
  .word EXTI0_IRQHandler
  .word EXTI1_IRQHandler
  .word EXTI2_IRQHandler
  .word EXTI3_IRQHandler
  .word EXTI4_IRQHandler
  .word DMA0_Channel0_IRQHandler
  .word DMA0_Channel1_IRQHandler
  .word DMA0_Channel2_IRQHandler
  .word DMA0_Channel3_IRQHandler
  .word DMA0_Channel4_IRQHandler
  .word DMA0_Channel5_IRQHandler
  .word DMA0_Channel6_IRQHandler
  .word ADC_IRQHandler
  .word CAN0_TX_IRQHandler
  .word CAN0_RX0_IRQHandler
  .word CAN0_RX1_IRQHandler
  .word CAN0_EWMC_IRQHandler
  .word EXTI5_9_IRQHandler
  .word TIMER0_BRK_TIMER8_IRQHandler
  .word TIMER0_UP_TIMER9_IRQHandler
  .word TIMER0_TRG_CMT_TIMER10_IRQHandler
  .word TIMER0_Channel_IRQHandler
  .word TIMER1_IRQHandler
  .word TIMER2_IRQHandler
  .word TIMER3_IRQHandler
  .word I2C0_EV_IRQHandler
  .word I2C0_ER_IRQHandler
  .word I2C1_EV_IRQHandler
  .word I2C1_ER_IRQHandler
  .word SPI0_IRQHandler
  .word SPI1_IRQHandler
  .word USART0_IRQHandler
  .word USART1_IRQHandler
  .word USART2_IRQHandler
  .word EXTI10_15_IRQHandler
  .word RTC_Alarm_IRQHandler
  .word USBFS_WKUP_IRQHandler
  .word TIMER7_BRK_TIMER11_IRQHandler
  .word TIMER7_UP_TIMER12_IRQHandler
  .word TIMER7_TRG_CMT_TIMER13_IRQHandler
  .word TIMER7_Channel_IRQHandler
  .word DMA0_Channel7_IRQHandler
  .word EXMC_IRQHandler
  .word SDIO_IRQHandler
  .word TIMER4_IRQHandler
  .word SPI2_IRQHandler
  .word UART3_IRQHandler
  .word UART4_IRQHandler
  .word TIMER5_DAC_IRQHandler
  .word TIMER6_IRQHandler
  .word DMA1_Channel0_IRQHandler
  .word DMA1_Channel1_IRQHandler
  .word DMA1_Channel2_IRQHandler
  .word DMA1_Channel3_IRQHandler
  .word DMA1_Channel4_IRQHandler
  .word ENET_IRQHandler
  .word ENET_WKUP_IRQHandler
  .word CAN1_TX_IRQHandler
  .word CAN1_RX0_IRQHandler
  .word CAN1_RX1_IRQHandler
  .word CAN1_EWMC_IRQHandler
  .word USBFS_IRQHandler
  .word DMA1_Channel5_IRQHandler
  .word DMA1_Channel6_IRQHandler
  .word DMA1_Channel7_IRQHandler
  .word USART5_IRQHandler
  .word I2C2_EV_IRQHandler
  .word I2C2_ER_IRQHandler
  .word USBHS_EP1_Out_IRQHandler
  .word USBHS_EP1_In_IRQHandler
  .word USBHS_WKUP_IRQHandler
  .word USBHS_IRQHandler
  .word DCI_IRQHandler
  .word 0
  .word TRNG_IRQHandler
  .word FPU_IRQHandler
  .word UART6_IRQHandler
  .word UART7_IRQHandler
  .word SPI3_IRQHandler
  .word SPI4_IRQHandler
  .word SPI5_IRQHandler
  .word 0
  .word TLI_IRQHandler
  .word TLI_ER_IRQHandler
  .word IPA_IRQHandler
.size g_pfnVectors, .-g_pfnVectors
