#include "main.h"
#include "clk.h"
#include "led.h"
#include "it.h"
#include "systick.h"
#include "delay.h"

void main (void)
{
    CLK_Config();
    CLK_Enable();
    it_init();
    led_init();
    systick_init();

    while(1)
    {
        delay_ms(500);
        led_toggle();
    }
}