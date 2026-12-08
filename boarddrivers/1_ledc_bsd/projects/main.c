#include "main.h"
#include "led.h"
#include "clk.h"

void main(void)
{
    CLK_Init();
    led_init();
    led(1);
    while(1);
}