#include "main.h"
#include "clk.h"
#include "led.h"
#include "delay.h"
#include "buzzer.h"
#include "it.h"
#include "exit.h"

void main (void)
{
    CLK_Config();
    CLK_Enable();
    it_init();
    led_init();
    buzzer_init();
    EXIT_init();
    
    while(1)
    {
        led_toggle();
        delay_ms(500);
    }
}