#ifndef __BSP_SPI_H
#define __BSP_SPI_H
#include "main.h"

typedef enum
{
    SPI_BURST_BYTE = 0,
    SPI_BURST_HALFWORD = 1,
    SPI_BURST_WORD = 2,
}SPI_BURST_LEN;

typedef enum
{
    SPI_CHANNEL_0 = 0,
    SPI_CHANNEL_1 = 1,
    SPI_CHANNEL_2 = 2,
    SPI_CHANNEL_3 = 3,
}SPI_CHANNEL;

typedef enum
{
    SPI_SPD_MODE_DISABLE = 0,
    SPI_SPD_MODE_ENABLE = 1,
}SPI_SPD_MODE;

typedef enum
{
    SPI_SPD_FALLING_EDGE = 0,
    SPI_SPD_LOW = 1,
}SPI_SPD_TRIGGER;

typedef enum
{
    DIV_1 = 0,
    DIV_2 = 1,
    DIV_4 = 2,
    DIV_8 = 3,
    DIV_16 = 4,
    DIV_32 = 5,
    DIV_64 = 6,
    DIV_128 = 7,
    DIV_256 = 8,
    DIV_512 = 9,
    DIV_1024 = 10,
    DIV_2048 = 11,
    DIV_4096 = 12,
    DIV_8192 = 13,
    DIV_16384 = 14,
    DIV_32768 = 15,
}SPI_CLK_POST_DIV;

typedef enum
{
    SPI_CPOL_0 = 0,
    SPI_CPOL_1 = 1,
}SPI_CPOL_MODE;

typedef enum
{
    SPI_CPHA_0 = 0,
    SPI_CPHA_1 = 1,
}SPI_CPHA_MODE;

typedef enum
{
    SPI_SLAVE = 0,
    SPI_MASTER = 1,
}SPI_MODE;

typedef enum
{
    SPI_DATA_IDLE_HIGH = 0,
    SPI_DATA_IDLE_LOW = 1,
}SPI_DATA_IDLE_STATE;

typedef struct
{
    ECSPI_Type *spi_base;
    SPI_MODE spi_mode;
    SPI_BURST_LEN spi_burst_len;
    SPI_CHANNEL spi_channel;
    SPI_SPD_MODE spi_spd;
    SPI_CLK_POST_DIV spi_clk_post_div;
    SPI_CPOL_MODE spi_cpol;
    SPI_CPHA_MODE spi_cpha;
    SPI_DATA_IDLE_STATE spi_data_idle_state;
    SPI_SPD_TRIGGER spi_spd_trigger;
}SPI_InitTypeDef;

#define SPI_ENABLE(x) \
do{x->CONREG |= (1U << 0);}while(0)

#define SPI_DISABLE(x) \
do{x->CONREG &= ~(1U << 0);}while(0)

#define SPI_TRANSMIT(x) \
do{x->CONREG |= (1U << 2);}while(0)

void SPI_Init(SPI_InitTypeDef *init);
void SPI_Transmit_Blocking(SPI_InitTypeDef *init, uint32_t *tx_data, uint32_t len);
void SPI_Transmit_Receive_Blocking(SPI_InitTypeDef *init, uint32_t *tx_data, uint32_t *rx_data, uint32_t len);
#endif