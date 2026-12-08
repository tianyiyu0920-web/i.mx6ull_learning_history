#ifndef     __BSP_LED_H
#define     __BSP_LED_H
#include "main.h"

void led_init(void);
void led(uint8_t state);
void led_toggle(void);

#endif