#include "buzzer.h"
#include "gpio.h"

void buzzer_init(void)
{
    IOMUXC_SetPinMux(IOMUXC_SNVS_SNVS_TAMPER1_GPIO5_IO01,0);
    IOMUXC_SetPinConfig(IOMUXC_SNVS_SNVS_TAMPER1_GPIO5_IO01, 0x10b0);

    GPIO_InitTypeDef buzzer_init;
    buzzer_init.mode = GPIO_MODE_OUTPUT;
    buzzer_init.init_state = GPIO_INIT_STATE_SET;
    gpio_init(GPIO5, &buzzer_init, 1);
}

void buzzer(uint8_t state)
{
    if (state)
    {
        GPIO5->DR &= ~(1 << 1);
    }
    else
    {
        GPIO5->DR |= (1 << 1);
    }
}
