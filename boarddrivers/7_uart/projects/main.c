#include "main.h"
#include "clk.h"
#include "led.h"
#include "uart.h"
#include "printf.h"


void main(void)
{
    CLK_Config();
    CLK_Enable();
    led_init();
    uart_init(UART1, 115200U);
    uint8_t date = 30;
    uint8_t month = 11;
    uint32_t number = 0;
    char c = 0;
    printf("I'm i.mx6ull, today is %d:%d\n", month, date);
    led(1);
    while(1)
    {
        printf("please enter a number\n");
        scanf("%d", &number);
        printf("the char you enter is: %x\n", number);
    }
}