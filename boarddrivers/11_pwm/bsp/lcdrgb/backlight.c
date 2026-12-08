#include "backlight.h"
#include "pwm.h"

PWM_InitTypeDef pwm_config;

void backlight_init(void)
{
    /* io init */
    IOMUXC_SetPinMux(IOMUXC_GPIO1_IO08_PWM1_OUT, 0);
    IOMUXC_SetPinConfig(IOMUXC_GPIO1_IO08_PWM1_OUT, 0XB090);
    pwm_config.clk = PWM_CLK_IPG;
    pwm_config.fifo_watermark = PWM_FIFO_WATERMARK_4;
    pwm_config.Instance = PWM1;
    pwm_config.mode = PWM_MODE_0;
    pwm_config.pwm_duty_default = 500;
    pwm_config.pwm_period = 1000;
    pwm_config.pwm_prescaler = 65;
    pwm_init(&pwm_config);
}