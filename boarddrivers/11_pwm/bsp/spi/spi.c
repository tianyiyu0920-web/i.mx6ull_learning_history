#include "spi.h"

void SPI_Init(SPI_InitTypeDef *init)
{
    init->spi_base->CONREG = 0;
    SPI_ENABLE(init->spi_base); 
    /* configure the SPI_Mode for target channel*/
    if(init->spi_mode)init->spi_base->CONREG |= (1U << (4 + init->spi_channel));
    /* configure the SPI_SPD_Mode */
    if (init->spi_spd == SPI_SPD_MODE_ENABLE)
    {
        if(init->spi_spd_trigger == SPI_SPD_FALLING_EDGE)
        {
            init->spi_base->CONREG |= (1U << 16);
        }
        else
        {
            init->spi_base->CONREG &= ~(2U << 16);
        }
    }
    /* Configure the SPI_Burst_Len */
    switch(init->spi_burst_len)
    {
        case SPI_BURST_BYTE:
            init->spi_base->CONREG |= (7U << 20);
            break;
        case SPI_BURST_HALFWORD:
            init->spi_base->CONREG |= (15U << 20);
            break;
        case SPI_BURST_WORD:
            init->spi_base->CONREG |= (31U << 20);
            break;
    }
    /* configure the clk post-divider the pre-divider is default 1 */
    init->spi_base->CONREG |= ((init->spi_clk_post_div) << 8);
    /* SMC for default value 0 so the XCH always control */
    /* configure spi CPOL_Mode and CPHA_Mode */
    if(init->spi_cpol)
    {
        init->spi_base->CONFIGREG |= (1U<< (20 + init->spi_channel));
        init->spi_base->CONFIGREG |= (1U << (4 + init->spi_channel));
    }
    else 
    {
        init->spi_base->CONFIGREG &= ~(1U << (20 + init->spi_channel));
        init->spi_base->CONFIGREG &= ~(1U << (4 + init->spi_channel));
    }
    if(init->spi_cpha)init->spi_base->CONFIGREG |= (1U << (init->spi_channel));
    else init->spi_base->CONFIGREG &= ~((1U << (init->spi_channel)));
    /* configure the data_line idle state */
    if(init->spi_data_idle_state)init->spi_base->CONFIGREG |= (1U << (16 +init->spi_channel));
    else init->spi_base->CONFIGREG &= ~((1U << (16 + init->spi_channel)));
    /* defaultly only one spi burst will be transmitted 
       so the bit 11-8 will be reset */
    init->spi_base->CONFIGREG &= ~(0xFU << 8);
}

void SPI_Transmit_Blocking(SPI_InitTypeDef *init, uint32_t *tx_data, uint32_t len)
{
    SPI_Transmit_Receive_Blocking(init, tx_data, NULL, len);
}

void SPI_Transmit_Receive_Blocking(SPI_InitTypeDef *init, uint32_t *tx_data, uint32_t *rx_data, uint32_t len)
{
    if (len == 0 || (tx_data == NULL && rx_data == NULL)) return;

    /* 1. Empty RX_FIFO */
    while (init->spi_base->STATREG & (1U << 3))
    {
        (void)init->spi_base->RXDATA;
    }

    /* 2. Select SPI channel */
    init->spi_base->CONREG &= ~(0x3U << 18);
    init->spi_base->CONREG |= ((init->spi_channel & 0x3U) << 18);

    /* 3. Unified TX/RX loop */
    for (uint32_t i = 0; i < len; i++)
    {
        uint32_t tx_val = (tx_data != NULL) ? tx_data[i] : 0xFFFFFFFFU;

        switch (init->spi_burst_len)
        {
            case SPI_BURST_BYTE:
                init->spi_base->TXDATA = (tx_val & 0xFFU);
                break;
            case SPI_BURST_HALFWORD:
                init->spi_base->TXDATA = (tx_val & 0xFFFFU);
                break;
            case SPI_BURST_WORD:
                init->spi_base->TXDATA = tx_val;
                break;
        }

        init->spi_base->CONREG |= (1U << 2);                    // trigger XCH
        while (init->spi_base->CONREG & (1U << 2));             // wait TX complete
        while ((init->spi_base->STATREG & (1U << 3)) == 0);     // wait RX ready

        uint32_t rx_val = init->spi_base->RXDATA;
        if (rx_data != NULL)
        {
            rx_data[i] = rx_val;
        }
    }
}