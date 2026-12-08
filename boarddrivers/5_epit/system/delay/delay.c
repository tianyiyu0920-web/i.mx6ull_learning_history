#include "delay.h"
#include "systick.h"

void delay_ms(uint32_t ms)
{
    uint32_t tick = get_tick();
    while(get_tick() - tick < ms);
}