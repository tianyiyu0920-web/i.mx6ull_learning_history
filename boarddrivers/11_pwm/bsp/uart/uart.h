#ifndef __BSD_UART1_H
#define __BSD_UART1_H
#include "main.h"

void uart_init(UART_Type *uart_base, uint32_t baudrate);
void uart_setbaudrate(UART_Type *base, unsigned int baudrate, unsigned int srcclock_hz);


void uart_puts(UART_Type *base, const char *str);
void uart_puthex(UART_Type *base, uint32_t val);
void putc(unsigned char c);
unsigned char getc(void);
int puts(const char* s);

static inline void uart_recv(UART_Type *uart_base, uint8_t *buff)
{
    *buff = (uart_base->URXD) & 0xffU;
}

static inline void uart_trx(UART_Type *uart_base, uint8_t *buff)
{
    uart_base->UTXD = *buff & 0xffU;
}

static inline void wait_trx_complete(UART_Type *uart_base)
{
    while((uart_base->USR2 & (1U << 3)) == 0);
}

static inline void wait_recv_data(UART_Type *uart_base)
{
    while((uart_base->USR2 & (1U << 0)) == 0);
}

static inline void uart_enable(UART_Type *uart_base)
{
    uart_base->UCR1 |= (1U << 0);
}

static inline void uart_disable(UART_Type *uart_base)
{
    uart_base->UCR1 &= ~(1U << 0);
}

#endif
