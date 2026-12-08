#include "main.h"
#include "clk.h"
#include "key.h"
#include "led.h"
#include "delay.h"
#include "buzzer.h"

void main (void)
{
    CLK_Config();
    CLK_Enable();
    key_init();
    led_init();
    buzzer_init();
    
    while(1)
    {
        led_toggle();
        delay_ms(500);
    }
}