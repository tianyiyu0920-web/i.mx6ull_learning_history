#include "uart.h"

void uart_ioinit(UART_Type *uart_base)
{
    uint32_t _uart_base = (uint32_t)uart_base;
    switch(_uart_base)
    {
        case((uint32_t)UART1):
            IOMUXC_SetPinMux(IOMUXC_UART1_TX_DATA_UART1_TX, 0);
            IOMUXC_SetPinConfig(IOMUXC_UART1_TX_DATA_UART1_TX, 0x10b0U);
            IOMUXC_SetPinMux(IOMUXC_UART1_RX_DATA_UART1_RX, 0);
            IOMUXC_SetPinConfig(IOMUXC_UART1_RX_DATA_UART1_RX, 0x10b0U);
            break;
        /******************************************************************* */
        default:
            break;
    }
}

void uart_init(UART_Type *uart_base, uint32_t baudrate)
{
    /* configure the UART_CLK_ROOT divider=1*/
    CCM->CSCDR1 &= ~(0x7fU);
    CCM->CCSR &= ~(1U << 0);
    /* set IOMUXC MUX PAD */
    uart_ioinit(uart_base);
    
    uart_base->UCR1 = 0;
    uart_base->UCR2 = 0;
    while((uart_base->UCR2 & (1 << 0)) == 0U);  // wait till SRST reset complete
    uart_base->UCR3 = 0;
    uart_base->UCR3 |= (1U << 2);       // set RXDMUXSEL
    uart_base->UCR4 = 0;
    uart_base->UCR2 |= (1U << 14);      // ignore he RTS pin
    uart_base->UCR2 |= (1U << 5);       // 8-bit word-size
    uart_base->UCR2 |= (1U << 2);       // transmitter enable
    uart_base->UCR2 |= (1U << 1);       // reciever enable
    //uart_base->UFCR &= ~(7U << 7);
    //uart_base->UFCR |= (5U << 7);       // set REF_CLK divider=1
    /* configure baudrate uart_clk_root=80Mhz baudrate=80Mhz(16 * (UBMR + 1)/(UBIR + 1))*/
    //uart_base->UBIR = 71;
	//uart_base->UBMR = 3124;
    uart_setbaudrate(uart_base, baudrate, 80000000U);
    /* UART1 enable */
    uart_enable(uart_base);
}

void uart_setbaudrate(UART_Type *base, uint32_t baudrate, uint32_t srcclock_hz)
{
    uint32_t numerator = 0u;		//分子 numerator Zähler
    uint32_t denominator = 0U;		//分母 denominator Nenner
    uint32_t divisor = 0U;
    uint32_t refFreqDiv = 0U;
    uint32_t divider = 1U;
    //uint64_t baudDiff = 0U;
    //uint64_t tempNumerator = 0U;
    //uint32_t tempDenominator = 0u;

    /* get the approximately maximum divisor */
    numerator = srcclock_hz;
    denominator = baudrate << 4;
    divisor = 1;

    while (denominator != 0)
    {
        divisor = denominator;
        denominator = numerator % denominator;
        numerator = divisor;
    }

    numerator = srcclock_hz / divisor;
    denominator = (baudrate << 4) / divisor;

    /* numerator ranges from 1 ~ 7 * 64k */
    /* denominator ranges from 1 ~ 64k */
    if ((numerator > (UART_UBIR_INC_MASK * 7)) || (denominator > UART_UBIR_INC_MASK))
    {
        uint32_t m = (numerator - 1) / (UART_UBIR_INC_MASK * 7) + 1;
        uint32_t n = (denominator - 1) / UART_UBIR_INC_MASK + 1;
        uint32_t max = m > n ? m : n;
        numerator /= max;
        denominator /= max;
        if (0 == numerator)
        {
            numerator = 1;
        }
        if (0 == denominator)
        {
            denominator = 1;
        }
    }
    divider = (numerator - 1) / UART_UBIR_INC_MASK + 1;

    switch (divider)
    {
        case 1:
            refFreqDiv = 0x05;
            break;
        case 2:
            refFreqDiv = 0x04;
            break;
        case 3:
            refFreqDiv = 0x03;
            break;
        case 4:
            refFreqDiv = 0x02;
            break;
        case 5:
            refFreqDiv = 0x01;
            break;
        case 6:
            refFreqDiv = 0x00;
            break;
        case 7:
            refFreqDiv = 0x06;
            break;
        default:
            refFreqDiv = 0x05;
            break;
    }
    /* Compare the difference between baudRate_Bps and calculated baud rate.
     * Baud Rate = Ref Freq / (16 * (UBMR + 1)/(UBIR+1)).
     * baudDiff = (srcClock_Hz/divider)/( 16 * ((numerator / divider)/ denominator).
     */
    /* tempNumerator = srcclock_hz;
    tempDenominator = (numerator << 4);
    divisor = 1;

    while (tempDenominator != 0)
    {
        divisor = tempDenominator;
        tempDenominator = tempNumerator % tempDenominator;
        tempNumerator = divisor;
    }
    tempNumerator = srcclock_hz / divisor;
    tempDenominator = (numerator << 4) / divisor;
    baudDiff = (tempNumerator * denominator) / tempDenominator;
    baudDiff = (baudDiff >= baudrate) ? (baudDiff - baudrate) : (baudrate - baudDiff);
    */
    /*if (baudDiff < (baudrate / 100) * 3)
    { */
        base->UFCR &= ~UART_UFCR_RFDIV_MASK;
        base->UFCR |= UART_UFCR_RFDIV(refFreqDiv);
        base->UBIR = UART_UBIR_INC(denominator - 1); //要先写UBIR寄存器，然后在写UBMR寄存器，3592页 
        base->UBMR = UART_UBMR_MOD(numerator / divider - 1);
}

void raise(int sig_nr) 
{

}

void uart_puts(UART_Type *base, const char *str)
{
    while (*str != '\0')
    {
        if (*str == '\n')
        {
            uint8_t cr = '\r';
            uart_trx(base, &cr);
            wait_trx_complete(base);
        }
        uart_trx(base, (uint8_t *)str);
        wait_trx_complete(base);
        str++;
    }
}

void uart_puthex(UART_Type *base, uint32_t val)
{
    uart_puts(base, "0x");
    for (int i = 28; i >= 0; i -= 4)
    {
        uint8_t nibble = (val >> i) & 0xFU;
        uint8_t c = (nibble < 10U) ? ('0' + nibble) : ('A' + (nibble - 10U));
        uart_trx(base, &c);
        wait_trx_complete(base);
    }
}

void putc(unsigned char c)
{
    UART1->UTXD = c;
    while((UART1->USR2 & (1U << 3)) == 0);
}

unsigned char getc(void)
{
    while(((UART1->USR2) & (1U << 0)) == 0);
    return UART1->URXD;
}

int puts(const char* s)
{
    while(*s != '\0')
    {
        putc(*s);
        s ++;
    }
    putc("\n");
    return 0;
}