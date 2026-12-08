#include "main.h"
#include "clk.h"
#include "systick.h"
#include "it.h"
#include "delay.h"
#include "led.h"
#include "lcdrgb.h"

int main(void)
{
    clk_config();
    clk_enable();
    it_init();
    systick_init();
    led_init();
    //lcdrgb_io_init();
    lcdrgb_init();
    while(1)
    {
        led_toggle();
        delay_ms(500);
    }
}