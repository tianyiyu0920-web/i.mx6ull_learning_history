#include "exit.h"
#include "it.h"
#include "buzzer.h"
#include "gpio.h"
#include "delay.h"

void GPIO1_Combined_16_31_IRQn_Handler(uint32_t irq_num, void *parameter)
{
    delay_ms(50);
    static uint8_t state = 1;
    state = !state;
    buzzer(state);
    GPIO1->ISR |= (1 << 18);
}

void EXIT_init(void)
{
    /* set IOMUXC MUX PAD Register*/
    IOMUXC_SetPinMux(IOMUXC_UART1_CTS_B_GPIO1_IO18, 0);
    IOMUXC_SetPinConfig(IOMUXC_UART1_CTS_B_GPIO1_IO18, 0x10000);
    /* Configure GPIO */
    GPIO_InitTypeDef exit_init;
    exit_init.init_state = GPIO_INIT_STATE_SET;
    exit_init.mode = GPIO_MODE_IT_FALLING;
    gpio_init(GPIO1, &exit_init, 18);
    /* Register IRQ Handler */
    irq_handler_register(GPIO1_Combined_16_31_IRQn, GPIO1_Combined_16_31_IRQn_Handler, NULL);
    /* Enable GIC IRQ*/
    GIC_EnableIRQ(GPIO1_Combined_16_31_IRQn);
}