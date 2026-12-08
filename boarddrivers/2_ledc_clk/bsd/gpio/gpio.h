#ifndef     __BSP_GPIO_H
#define     __BSP_GPIO_H
#include "main.h"

typedef enum _gpio_mode
{
    GPIO_MODE_INPUT = 0U,
    GPIO_MODE_OUTPUT = 1U,
    GPIO_MODE_IT_HIGH = 2U,
    GPIO_MODE_IT_LOW = 3U,
    GPIO_MODE_IT_RISING = 4U,
    GPIO_MODE_IT_FALLING = 5U,
    GPIO_MODE_IT_BOTH_EDGE = 6U,
}GPIO_MODE;

typedef enum _gpio_init_state
{
    GPIO_INIT_STATE_RESET = 0U,
    GPIO_INIT_STATE_SET = 1U,
}GPIO_INIT_STATE;

typedef struct
{
    GPIO_MODE mode;
    GPIO_INIT_STATE init_state;
}GPIO_InitTypeDef;


void gpio_init(GPIO_InitTypeDef *init, GPIO_Type *base, uint8_t pin);

#endif
