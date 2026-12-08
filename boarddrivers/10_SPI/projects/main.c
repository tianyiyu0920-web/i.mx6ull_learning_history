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

int main(void)
{
    clk_config();
    clk_enable();
    it_init();
    systick_init();
    led_init();
    uart_init(UART1, 115200);
    lcdrgb_init();
    icm20608_init();
    uint8_t ID = 0;
    uint8_t accel_x_h = 0;
    uint8_t accel_x_l = 0;
    uint16_t x = 0;
    uint16_t y = 0;
    icm20608_read(ICM20_WHO_AM_I, &ID);
    
    char string[30] = {0};
    sprintf(string, "ID_icm20608: 0x%.2x", ID);
    lcdrgb_write_string(display_buff_0, &x, &y, "ID:", 0x0000FF);
    lcdrgb_write_number_hex(display_buff_0, &x, &y, ID, 0x00FF0000);
    led(1);
    while(1)
    {
        memset(display_buff_0, 0, sizeof(display_buff_0));
        x = 0;
        y = 1;
        icm20608_get_value();
        lcdrgb_write_string(display_buff_0, &x, &y, "accel_x=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.accel_x_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "o/s\r\n", 0x00FF0000);
        lcdrgb_write_string(display_buff_0, &x, &y, "accel_y=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.accel_y_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "o/s\r\n", 0x00FF0000);
        lcdrgb_write_string(display_buff_0, &x, &y, "accel_z=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.accel_z_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "o/s\r\n", 0x00FF0000);
        lcdrgb_write_string(display_buff_0, &x, &y, "gyro_x=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.gyro_x_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "g\r\n", 0x00FF0000);
        lcdrgb_write_string(display_buff_0, &x, &y, "gyro_y=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.gyro_y_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "g\r\n", 0x00FF0000);
        lcdrgb_write_string(display_buff_0, &x, &y, "gyro_z=",0x00FFFF00);
        lcdrgb_write_number_float(display_buff_0, &x, &y, _icm20608_dev.gyro_z_act,2,0x0000FF);
        lcdrgb_write_string(display_buff_0, &x, &y, "g\r\n", 0x00FF0000);
        
        led_toggle();
        delay_ms(500);
    }
}