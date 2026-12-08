#include "delay.h"

void delay_short(volatile uint32_t count)
{
    while (count--);
}

void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_short(0x7ff);
    }
}