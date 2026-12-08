#ifndef __BSP_BACKLIGHT_H
#define __BSP_BACKLIGHT_H
#include "main.h"
#include "pwm.h"

extern PWM_InitTypeDef pwm_config;

void backlight_init(void);

#endif
