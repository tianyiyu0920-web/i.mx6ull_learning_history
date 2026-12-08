#include "led.h"
#include "gpio.h"
#include "gpt.h"
#include "delay.h"

void led_init(void)
{
    IOMUXC_SetPinMux(IOMUXC_GPIO1_IO03_GPIO1_IO03, 0);
    IOMUXC_SetPinConfig(IOMUXC_GPIO1_IO03_GPIO1_IO03, 0x10b0);

    GPIO_InitTypeDef led_init;
    led_init.mode = GPIO_MODE_OUTPUT;
    led_init.init_state = GPIO_INIT_STATE_SET;
    gpio_init(GPIO1,&led_init,  3);
}

void led(uint8_t state)
{
    if (state)
    {
        GPIO1->DR &= ~(1 << 3);
    }
    else
    {
        GPIO1->DR |= (1 << 3);
    }
}

void led_toggle(void)
{
    if(GPIO1->DR & (1 << 3))led(1);
    else led(0);
}