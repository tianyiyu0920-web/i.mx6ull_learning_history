#include "i2c.h"
#include "systick.h"

void I2C1_io_init()
{
    IOMUXC_SetPinMux(IOMUXC_UART4_RX_DATA_I2C1_SDA, 1);
    IOMUXC_SetPinConfig(IOMUXC_UART4_RX_DATA_I2C1_SDA, 0x70B0);
    IOMUXC_SetPinMux(IOMUXC_UART4_TX_DATA_I2C1_SCL, 1);
    IOMUXC_SetPinConfig(IOMUXC_UART4_TX_DATA_I2C1_SCL, 0x70B0);
}

void I2C_init(I2C_Init_TypeDef const*base)
{
    base->Instance->I2CR = 0U;            // reset i2c
    switch(base->I2C_Speed_Mode)
    {
        case I2C_SPEED_HIGH:
            base->Instance->IFDR = (0xDU << 0);     // perclk_clk_root=66Mhz;/160=412.5Khz
            break;
        case I2C_SPEED_LOW:                         
            base->Instance->IFDR = (0x15U << 0);    // perclk_clk_root=66Mhz;/640=103.125Khz
            break;
    }
	base->Instance->I2SR = 0;           // clear flag
	I2C_ENABLE(base->Instance);
}

static I2C_State_TypeDef I2C_Write_Polling(I2C_Type *base, uint8_t data)
{
    I2C_CLR_FLAG(base, I2C_IIF_FLAG);
    I2C_WRITE(base, data);
    if(I2C_Wait_Flag_Timeout(base, I2C_IIF_FLAG, SET, 100U) != I2C_OK)
    return I2C_TIMEOUT;
    I2C_CLR_FLAG(base, I2C_IIF_FLAG);
    if(((base->I2SR >> 4) & 1U) == 1U)
    {
        I2C_CLR_FLAG(base, I2C_IAL_FLAG);
        I2C_DISABLE(base);
        return I2C_IAR;
    }
    if(((base->I2SR >> 0) & 1U) == 1U)
    {
        I2C_STOP(base);
        if(I2C_Wait_Flag_Timeout(base, I2C_IBB_FLAG, SET, 100U) != I2C_OK)
        return I2C_TIMEOUT;
        I2C_DISABLE(base);
        return I2C_ERROR;
    }
    return I2C_OK;
}

I2C_State_TypeDef I2C_Transfer(I2C_Transfer_TypeDef const*hi2c)
{
    I2C_State_TypeDef return_val;
    if(hi2c->I2C_Direction == I2C_READ &&
       hi2c->Data_Len == 0)return I2C_OK;
    uint8_t data = 0;
    I2C_ENABLE(hi2c->Instance);
    if(I2C_Wait_Flag_Timeout(hi2c->Instance, I2C_IBB_FLAG, RESET, 100) != I2C_OK)
    return I2C_TIMEOUT;
    if(hi2c->I2C_Direction == I2C_WRITE || hi2c->Register_Len != 0U)
    {
        data = ((hi2c->Slave_Address << 1) | 0);
        I2C_START(hi2c->Instance);
        I2C_SET_TRANSMIT(hi2c->Instance);
        return_val = I2C_Write_Polling(hi2c->Instance, data);
        if(return_val != I2C_OK) return return_val;
    }
    for(uint8_t i=hi2c->Register_Len;i--;)
    {
        data = (hi2c->Register_Address) >> (i * 8);
        return_val = I2C_Write_Polling(hi2c->Instance, data);
        if(return_val != I2C_OK) return return_val;
    }
    /* judge to wirte or to read; write to send the rest data; read send repeat_start*/
    if(hi2c->I2C_Direction == I2C_WRITE)
    {
        for(uint32_t i=0;i<hi2c->Data_Len;i++)
        {
            return_val = I2C_Write_Polling(hi2c->Instance ,hi2c->Data_Buff[i]);
            if(return_val != I2C_OK) return return_val;
        }
        I2C_STOP(hi2c->Instance);
        if(I2C_Wait_Flag_Timeout(hi2c->Instance, I2C_IBB_FLAG, RESET, 100U) != I2C_OK)
        return I2C_TIMEOUT;
    }
    else
    {
        if(((hi2c->Instance->I2CR >> 5) & 1U) == 1)
        {
            I2C_REPEAT_START_SIGNAL(hi2c->Instance);
        }
        else
        {
            I2C_START(hi2c->Instance);
        }
        I2C_SET_TRANSMIT(hi2c->Instance);
        data = (hi2c->Slave_Address << 1) | 1U;
        return_val = I2C_Write_Polling(hi2c->Instance, data);
        if(return_val != I2C_OK) return return_val;
        I2C_SET_RECEIVE(hi2c->Instance);
        if(hi2c->Data_Len == 1)I2C_DISABLE_ACK(hi2c->Instance);
        else I2C_ENABLE_ACK(hi2c->Instance);
        /* dummy read to trigger the data output */
        I2C_READ(hi2c->Instance, data);
        for(uint32_t i=0;i<hi2c->Data_Len;i++)
        {
            if(I2C_Wait_Flag_Timeout(hi2c->Instance, I2C_IIF_FLAG, SET, 100U) != I2C_OK)
            return I2C_TIMEOUT;
            I2C_CLR_FLAG(hi2c->Instance, I2C_IIF_FLAG);
            if((i == (hi2c->Data_Len - 2)) && (hi2c->Data_Len > 1))
            {
                I2C_DISABLE_ACK(hi2c->Instance);
            }
            else if((hi2c->Data_Len > 1) && (i < (hi2c->Data_Len - 2)))
            {
                I2C_ENABLE_ACK(hi2c->Instance);
            }
            if(i == (hi2c->Data_Len - 1))
            {
                I2C_STOP(hi2c->Instance);
                if(I2C_Wait_Flag_Timeout(hi2c->Instance, I2C_IBB_FLAG, RESET, 100U) != I2C_OK)
                return I2C_TIMEOUT;
            }
            I2C_READ(hi2c->Instance, hi2c->Data_Buff[i]);   
        }
    }
    I2C_DISABLE(hi2c->Instance);
    return I2C_OK;
}

