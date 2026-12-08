#include "ICM20608.h"
#include "spi.h"
#include "gpio.h"
#include "delay.h"

uint32_t tx_buff[100];
uint32_t rx_buff[100];
SPI_InitTypeDef spi_init = {0};
struct icm20608_dev_struc _icm20608_dev = {0};

void _spi_init(void)
{
    spi_init.spi_base = ECSPI3;
    spi_init.spi_burst_len = SPI_BURST_BYTE;
    spi_init.spi_channel = SPI_CHANNEL_0;
    spi_init.spi_clk_post_div = DIV_16;
    spi_init.spi_cpha = SPI_CPHA_0;
    spi_init.spi_cpol = SPI_CPOL_0;
    spi_init.spi_data_idle_state = SPI_DATA_IDLE_HIGH;
    spi_init.spi_mode = SPI_MASTER;
    spi_init.spi_spd = SPI_SPD_MODE_DISABLE;
    SPI_Init(&spi_init);

    spi_init.spi_base->PERIODREG = 0x1000U;
}

void icm20608_init()
{
    IOMUXC_SetPinMux(IOMUXC_UART2_RX_DATA_ECSPI3_SCLK, 0);
	IOMUXC_SetPinMux(IOMUXC_UART2_CTS_B_ECSPI3_MOSI, 0);
	IOMUXC_SetPinMux(IOMUXC_UART2_RTS_B_ECSPI3_MISO, 0);
    IOMUXC_SetPinConfig(IOMUXC_UART2_RX_DATA_ECSPI3_SCLK, 0x10B1);
	IOMUXC_SetPinConfig(IOMUXC_UART2_CTS_B_ECSPI3_MOSI, 0x10B1);
	IOMUXC_SetPinConfig(IOMUXC_UART2_RTS_B_ECSPI3_MISO, 0x10B1);
    IOMUXC_SetPinMux(IOMUXC_UART2_TX_DATA_GPIO1_IO20, 0);
	IOMUXC_SetPinConfig(IOMUXC_UART2_TX_DATA_GPIO1_IO20, 0X10B0);

    GPIO_InitTypeDef _gpio_init;
    _gpio_init.init_state = GPIO_INIT_STATE_SET;
    _gpio_init.mode = GPIO_MODE_OUTPUT;
    gpio_init(GPIO1, &_gpio_init, 20);
    _spi_init();

    icm20608_write(ICM20_PWR_MGMT_1, 0x80);
    delay_ms(50);
    icm20608_write(ICM20_PWR_MGMT_1, 0x01);
    delay_ms(50);
    icm20608_write(ICM20_SMPLRT_DIV, 0x00);
    icm20608_write(ICM20_GYRO_CONFIG, 0x18);
    icm20608_write(ICM20_ACCEL_CONFIG, 0x18);
    icm20608_write(ICM20_CONFIG, 0x04);
    icm20608_write(ICM20_ACCEL_CONFIG, 0x04);
    icm20608_write(ICM20_PWR_MGMT_2, 0x00);
    icm20608_write(ICM20_LP_MODE_CFG, 0x00);
    icm20608_write(ICM20_FIFO_EN, 0x00);
    
}

void icm20608_write(uint8_t reg, uint8_t data)
{
    reg &= ~0x80;
    SS_0;
    tx_buff[0] = reg;
    tx_buff[1] = data;
    SPI_Transmit_Blocking(&spi_init, tx_buff, 2);
    SS_1;
}

void icm20608_read(uint8_t reg, uint8_t *buff)
{
    reg |= 0x80;
    SS_0;
    tx_buff[0] = reg;
    tx_buff[1] = 0xFFFFFFFFU;
    SPI_Transmit_Blocking(&spi_init, tx_buff, 1);
    SPI_Transmit_Receive_Blocking(&spi_init, NULL, rx_buff, 1);
    SS_1;
    *buff = rx_buff[0];
}

void icm20608_get_value(void)
{
    uint8_t reg = ICM20_ACCEL_XOUT_H | 0x80;
    SS_0;
    tx_buff[0] = reg;
    SPI_Transmit_Blocking(&spi_init, tx_buff, 1);
    SPI_Transmit_Receive_Blocking(&spi_init, NULL, rx_buff, 14);
    SS_1;

    _icm20608_dev.accel_x_adc = (signed short)((rx_buff[0] << 8) | rx_buff[1]); 
	_icm20608_dev.accel_y_adc = (signed short)((rx_buff[2] << 8) | rx_buff[3]); 
	_icm20608_dev.accel_z_adc = (signed short)((rx_buff[4] << 8) | rx_buff[5]); 
	_icm20608_dev.temp_adc    = (signed short)((rx_buff[6] << 8) | rx_buff[7]); 
	_icm20608_dev.gyro_x_adc  = (signed short)((rx_buff[8] << 8) | rx_buff[9]); 
	_icm20608_dev.gyro_y_adc  = (signed short)((rx_buff[10] << 8) | rx_buff[11]);
	_icm20608_dev.gyro_z_adc  = (signed short)((rx_buff[12] << 8) | rx_buff[13]);

    _icm20608_dev.accel_x_act = _icm20608_dev.accel_x_adc / 16.4f;
    _icm20608_dev.accel_y_act = _icm20608_dev.accel_y_adc / 16.4f;
    _icm20608_dev.accel_z_act = _icm20608_dev.accel_z_adc / 16.4f;
    _icm20608_dev.temp_act = (((float)(_icm20608_dev.temp_adc) - 25 ) / 326.8f + 25) * 100;
    _icm20608_dev.gyro_x_act = _icm20608_dev.gyro_x_adc / 2.048f;
    _icm20608_dev.gyro_y_act = _icm20608_dev.gyro_y_adc / 2.048f;
    _icm20608_dev.gyro_z_act = _icm20608_dev.gyro_z_adc / 2.048f;
}
