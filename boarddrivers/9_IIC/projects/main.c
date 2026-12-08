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

int main(void)
{
    clk_config();
    clk_enable();
    it_init();
    systick_init();
    led_init();
    uart_init(UART1, 115200);
    lcdrgb_init();
#if 0    
    printf("hello I'm imx6ull\r\n");
    puts("hello I'm imx6ull\r\n");
    if(ap3216c_init() == 0)
    {
        puts("ap3216c_init success");
    }
    else
    {
        puts("ap3216c_init fail");
    }
    uint16_t ALS = 0;
#endif
    uint16_t x = 0;
    uint16_t y = 0;
    lcdrgb_write_string(display_buff_0, &x, &y, "I'm imx6ull", 0x00FFFFFF);

    x = 0;
    y = 1;
    lcdrgb_write_number_dec(display_buff_0, &x, &y, -3214, 0x00ffffffU);
    x = 0;
    y = 2;
    lcdrgb_write_number_hex(display_buff_0, &x, &y, -255, 0x00FFFFFFU);
    x = 0;
    y = 3;
    lcdrgb_write_number_float(display_buff_0, &x, &y, 255.255, 3, 0x00FFFFFFU);
    while(1)
    {
        led_toggle();
        //ALS = ap3216c_read_ALS();
        //printf("ALS = 0x%.4x\r\n", ALS);
        delay_ms(500);
    }
}