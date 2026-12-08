#include "pwm.h"

void pwm_init(PWM_InitTypeDef *config)
{
    /* reset pwm */
    config->Instance->PWMCR |= (1 << 3);
    while(config->Instance->PWMCR & (1 << 3)); // wait for reset complete
    /* set pwm FIFO watermark */
    config->Instance->PWMCR &= ~(0x3U << 26);
    config->Instance->PWMCR |= (config->fifo_watermark << 26);
    /* bit25-20 set 0 stop_dozen_debug_mode defaulty disabled byte ordering remains the same 
       Half word swapping does not take place */
    /* set pwm mode */
    config->Instance->PWMCR &= ~(0x3U << 18);
    config->Instance->PWMCR |= (config->mode << 18);
    /* set pwm clock */
    config->Instance->PWMCR &= ~(0x3U << 16);
    config->Instance->PWMCR |= (config->clk << 16);
    /* set pwm repeat */
    config->Instance->PWMCR &= ~(0x3U << 1);
    config->Instance->PWMCR |= (config->repeat << 1);
    /* set pwm prescaler */
    config->Instance->PWMCR &= ~(0xfffU << 4);
    config->Instance->PWMCR |= ((config->pwm_prescaler & 0xfffU) << 4);
    /* set pwm period */
    config->Instance->PWMPR = config->pwm_period & 0xffffU;
    /* set pwm duty default */
    config->Instance->PWMSAR = config->pwm_duty_default & 0xffffU;
    /* enable pwm */
    PWM_ENABLE(config->Instance);
}

void pwm_set_duty(PWM_InitTypeDef *config, uint16_t duty)
{
    /* check the FIFO status */
    while((config->Instance->PWMSR & (7U << 0)) >= 4);
    /* set the duty cycle */
    config->Instance->PWMSAR = duty;
}