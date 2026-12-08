#include "main.h"
#include "clk.h"
#include "systick.h"
#include "it.h"
#include "delay.h"
#include "led.h"
#include "lcdrgb.h"
#include "uart.h"
#include "stdio.h"
#include "ap3216c.h"
#include "lcdrgb_api.h"
#include "ICM20608.h"
#include "backlight.h"

int main(void)
{
    clk_config();
    clk_enable();
    it_init();
    systick_init();
    led_init();
    uart_init(UART1, 115200);
    lcdrgb_init();
    backlight_init();
    uint16_t x = 0;
    uint16_t y = 0;
    uint16_t hell = 500;
    uint16_t increment = 100;
    lcdrgb_write_string(display_buff_0, &x, &y, "I'm imx.6ull", 0x0000FF);
    led(1);
    while(1)
    {
        hell += increment;
        pwm_set_duty(&pwm_config, hell);
        if(hell >= 1000 || hell <= 0)increment = -increment;
        led_toggle();
        delay_ms(500);
    }
}