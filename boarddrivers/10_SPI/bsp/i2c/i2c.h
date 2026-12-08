#ifndef __BSP_IIC_H
#define __BSP_IIC_H
#include "main.h"
#include "systick.h"

typedef enum
{
    RESET = 0,
    SET = 1,
}I2C_FLAG;

typedef enum
{
    I2C_SPEED_LOW = 0,
    I2C_SPEED_HIGH = 1,
}I2C_SPEED_MODE;

typedef struct
{
    I2C_Type *Instance;
    I2C_SPEED_MODE I2C_Speed_Mode;
}I2C_Init_TypeDef;

typedef enum
{
    I2C_WRITE = 0,
    I2C_READ = 1,
}_I2C_Direction;

typedef struct 
{
    I2C_Type *Instance;
    _I2C_Direction I2C_Direction;
    uint8_t Slave_Address;
    uint32_t Register_Address;
    uint8_t Register_Len;
    uint8_t *Data_Buff;
    uint8_t Data_Len;
}I2C_Transfer_TypeDef;

typedef enum
{
    I2C_OK = 0,
    I2C_TIMEOUT = 1,
    I2C_IAR = 2,
    I2C_ERROR = 3,
}I2C_State_TypeDef;

#define I2C_ENABLE(x) \
do{x->I2CR |= (1U << 7);}while(0)

#define I2C_DISABLE(x) \
do{x->I2CR &= ~(1U << 7);}while(0)

#define I2C_ENABLE_IT(x) \
do{x->I2CR |= (1U << 6);}while(0)

#define I2C_DISABLE_IT(x) \
do{x->I2CR &= ~(1U << 6);}while(0)

#define I2C_START(x) \
do{x->I2CR |= (1U << 5);}while(0)

#define I2C_STOP(x) \
do{x->I2CR &= ~(1U << 5);}while(0)

#define I2C_SET_TRANSMIT(x) \
do{x->I2CR |= (1U << 4);}while(0)

#define I2C_SET_RECEIVE(x) \
do{x->I2CR &= ~(1U << 4);}while(0)

#define I2C_ENABLE_ACK(x) \
do{x->I2CR &= ~(1U << 3);}while(0)

#define I2C_DISABLE_ACK(x) \
do{x->I2CR |= (1U << 3);}while(0)

#define I2C_REPEAT_START_SIGNAL(x) \
do{x->I2CR |= (1U << 2);}while(0)

#define I2C_CLR_FLAG(x, y)  \
do{x->I2SR &= ~(y);}while(0)

#define I2C_WRITE(x, y) \
do{x->I2DR = (uint8_t)(y);}while(0)

#define I2C_READ(x, y) \
do{y = (uint8_t)(x)->I2DR;}while(0)

#define I2C_IIF_FLAG    (1U << 1)
#define I2C_IAL_FLAG    (1U << 4)
#define I2C_IBB_FLAG    (1U << 5)
#define I2C_IAAS_FLAG   (1U << 6)
#define I2C_ICF_FLAG    (1U << 7)

static inline I2C_State_TypeDef I2C_Wait_Flag_Timeout(I2C_Type *base, uint32_t flag, I2C_FLAG state,uint32_t ms)
{
    uint32_t tick = get_tick();
    while((!(base->I2SR & flag)) == state)
    {
        if((get_tick() - tick) > ms)return I2C_TIMEOUT;
    }
    return I2C_OK;
}

void I2C1_io_init();
void I2C_init(I2C_Init_TypeDef const*base);
I2C_State_TypeDef I2C_Transfer(I2C_Transfer_TypeDef const*hi2c);

#endif
