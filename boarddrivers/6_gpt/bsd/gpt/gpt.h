#ifndef     __BSD_GPT_H
#define     __BSD_GPT_H
#include "main.h"

#define GPT1_START()    \
    do{GPT1->CR |= (1U << 0);}while(0)

#define GPT1_STOP()     \
    do{GPT1->CR &= ~(1U << 0);}while(0)

#define GPT2_START()    \
    do{GPT2->CR |= (1U << 0);}while(0)

#define GPT2_STOP()     \
    do{GPT2->CR &= ~(1U << 0);}while(0)

#define OF1IE (1U << 0)
#define OF2IE (1U << 1)
#define OF3IE (1U << 2)
#define IF1IE (1U << 3)
#define IF2IE (1U << 4)
#define ROVIE (1U << 5)

#define GPT1_ENABLE_IT(x)   \
    do{GPT1->IR |= (x);}while(0)

#define GPT1_DISABLE_IT(x)  \
    do{GPT1->IR &= ~(x);}while(0)

#define GPT2_ENABLE_IT(x)   \
    do{GPT2->IR |= (x);}while(0)

#define GPT2_DISABLE_IT(x)  \
    do{GPT2->IR &= ~(x);}while(0)

typedef enum
{
    GPT_RESTART = 0,
    GPT_FREE_RUNNING = 1,
}GPT_MODE;

typedef enum
{
    GPT_CLK_SRC_NOCLK = 0,
    GPT_CLK_SRC_IPG = 1,
    GPT_CLK_SRC_IPG_HIGH_FREQ = 2,
    GPT_CLK_SRC_EXT = 3,
    GPT_CLK_SRC_IPG_LOW_FREQ = 4,
    GPT_CLK_SRC_OCS = 5,
}GPT_CLK_SRC;

typedef enum
{
    GPT_OCM_DISABLED = 0,
    GPT_OCM_TOGGLE = 1,
    GPT_OCM_CLEAR = 2,
    GPT_OCM_SET = 3,
    GPT_GENERATE_LOW_PULSE = 4,
}GPT_OCM_MODE;

typedef enum
{
    GPT_ICM_DISABLED = 0,
    GPT_ICM_RISING_EDGE = 1,
    GPT_ICM_FALLING_EDGE = 2,
    GPT_ICM_BOTH_EDGES = 3,
}GPT_ICM_MODE;

typedef struct
{
    GPT_OCM_MODE ocm_mode_1;
    uint32_t compare_value_1;
    GPT_OCM_MODE ocm_mode_2;
    uint32_t compare_value_2;
    GPT_OCM_MODE ocm_mode_3;
    uint32_t compare_value_3;
}GPT_OCM_CONFIG_TypeDef;
;

typedef struct
{
    GPT_ICM_MODE icm_mode_1;
    GPT_ICM_MODE icm_mode_2;
}GPT_ICM_CONFIG_TypeDef;

typedef struct
{
    GPT_MODE gpt_mode;
    GPT_CLK_SRC gpt_clk_src;
    uint32_t prescaler;
}GPT_InitTypeDef;

void gpt_init(GPT_Type *gpt_base, GPT_InitTypeDef *config);
void gpt_ocm_config(GPT_Type *gpt_base, GPT_OCM_CONFIG_TypeDef *config);
void gpt_icm_config(GPT_Type *gpt_base, GPT_ICM_CONFIG_TypeDef *config);
void gpt1_irq_handler(uint32_t irq_number, void *parameter);

#endif
