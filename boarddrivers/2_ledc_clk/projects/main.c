#include "main.h"
#include "led.h"
#include "clk.h"
#include "delay.h"

void main(void)
{
    CLK_Config();
    CLK_Enable();
    led_init();
    while(1)
    {
        led(1);
        delay_ms(500);
        led(0);
        delay_ms(500);
    }
}