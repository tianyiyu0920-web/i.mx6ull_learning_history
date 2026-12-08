#include "key.h"
#include "gpio.h"

void key_init(void)
{
    IOMUXC_SetPinMux(IOMUXC_UART1_CTS_B_GPIO1_IO18, 0);
    IOMUXC_SetPinConfig(IOMUXC_UART1_CTS_B_GPIO1_IO18, 0x10000);

    GPIO_InitTypeDef gpio_init_struct;
    gpio_init_struct.mode = GPIO_MODE_INPUT;
    gpio_init_struct.init_state = GPIO_INIT_STATE_RESET;
    gpio_init(&gpio_init_struct, GPIO1, 18);
}

uint8_t key_scan(void)
{
    uint8_t flag = 0;
    if(!(GPIO1->DR & (1 << 18)))flag |= KEY_0;
    return flag;
}