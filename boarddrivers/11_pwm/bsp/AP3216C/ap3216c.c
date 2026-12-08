#include "ap3216c.h"
#include "i2c.h"
#include "delay.h"

I2C_Transfer_TypeDef ap3216c_i2c = {0};
I2C_Init_TypeDef i2c1_init = {0};
uint8_t ap3216c_data_buff[50] = {0};

int8_t ap3216c_init(void)
{
    i2c1_init.I2C_Speed_Mode = I2C_SPEED_LOW;
    i2c1_init.Instance = I2C1;
    I2C1_io_init();
    I2C_init(&i2c1_init);
    /* ap3126c Soft Reset */
    ap3216c_i2c.Slave_Address = AP3216C_ADD;
    ap3216c_i2c.Register_Address = AP3216C_SYSTEMCONG;
    ap3216c_i2c.Instance = I2C1;
    ap3216c_i2c.Register_Len = 1;
    ap3216c_i2c.Data_Buff = ap3216c_data_buff;
    ap3216c_i2c.Data_Len = 1;
    ap3216c_i2c.I2C_Direction = I2C_WRITE;
    ap3216c_data_buff[0] = 0x4U;
    I2C_Transfer(&ap3216c_i2c);
    delay_ms(50);
    /* ap3216c enable ALS */
    ap3216c_data_buff[0] = 0x1U;
    I2C_Transfer(&ap3216c_i2c);
    /* ap3216c_i2c SYSTEMCONG reload to verify wether the Init success */
    ap3216c_i2c.I2C_Direction = I2C_READ;
    ap3216c_data_buff[0] = 0U;
    I2C_Transfer(&ap3216c_i2c);
    uint8_t data = ap3216c_data_buff[0];
    if(data == 1U)return 0;
    else return -1;
}

uint16_t ap3216c_read_ALS(void)
{
    uint16_t data = 0;
    ap3216c_i2c.Slave_Address = AP3216C_ADD;
    ap3216c_i2c.Data_Buff = ap3216c_data_buff;
    ap3216c_i2c.Data_Len = 1;
    ap3216c_i2c.Instance = I2C1;
    ap3216c_i2c.Register_Address = 0x0C;
    ap3216c_i2c.Register_Len = 1;
    ap3216c_i2c.I2C_Direction = I2C_READ;
    I2C_Transfer(&ap3216c_i2c);
    data |= (uint16_t)ap3216c_data_buff[0];
    ap3216c_i2c.Register_Address = 0x0D;
    I2C_Transfer(&ap3216c_i2c);
    data |= (((uint16_t)ap3216c_data_buff[0]) << 8);
    return data;
}