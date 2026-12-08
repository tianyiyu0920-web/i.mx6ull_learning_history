#ifndef __BSP_PWM_H
#define __BSP_PWM_H
#include "main.h"

#define PWM_ENABLE(x) \
do{(x)->PWMCR |= (1 << 0);}while(0)

#define PWM_DISABLE(x) \
do{(x)->PWMCR &= ~(1 << 0);}while(0)

#define PWM_SET_PERIOD(x, y) \
do{(x)->PWMPR = (y) & 0xffffU;}while(0)

typedef enum
{
    PWM_FIFO_WATERMARK_1 = 0,
    PWM_FIFO_WATERMARK_2 = 1,
    PWM_FIFO_WATERMARK_3 = 2,
    PWM_FIFO_WATERMARK_4 = 3,
}PWM_FIFO_WATERMARK;

typedef enum
{
    PWM_MODE_0 = 0,
    PWM_MODE_1 = 1, 
    PWM_MODE_DISCONNECT = 2,
}PWM_MODE;

typedef enum
{
    PWM_CLK_OFF = 0,
    PWM_CLK_IPG = 1,
    PWM_CLK_HIGH_FREQ = 2,
    PWM_CLK_32K = 3,
}PWM_CLK;

typedef enum
{
    PWM_REPEAT_ONCE = 0,
    PWM_REPEAT_TWICE = 1,
    PWM_REPEAT_FOUR = 2,
    PWM_REPEAT_EIGHT = 3,
}PWM_REPEAT;

typedef struct
{
    PWM_Type *Instance;
    PWM_FIFO_WATERMARK fifo_watermark;
    PWM_MODE mode;
    PWM_CLK clk;
    PWM_REPEAT repeat;
    uint16_t pwm_prescaler;
    uint16_t pwm_period;
    uint16_t pwm_duty_default;
}PWM_InitTypeDef;

void pwm_init(PWM_InitTypeDef *pwm_init);
void pwm_set_duty(PWM_InitTypeDef *config, uint16_t duty);
#endif
