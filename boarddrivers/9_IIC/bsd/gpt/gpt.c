#include "gpt.h"
#include "led.h"

/* the STOPEN, WAITEN, and DBGEN is default disabled, and ENMOD is default enabled */
void gpt_init(GPT_Type *gpt_base, GPT_InitTypeDef *config)
{
    uint32_t _prescaler = config->prescaler - 1;
    if(_prescaler > 4095U)
    {
        _prescaler = 4095U;
    }
    gpt_base->CR = 0; // Disable GPT Output
    gpt_base->IR = 0; // Disable interrupts
    gpt_base->CR |= (1U << 15);  // Assert the software reset bit to reset the GPT
    while(gpt_base->CR & (1U << 15)); // Wait for the GPT to be ready
    gpt_base->CR |= (config->gpt_clk_src << 6); // Set CLKSRC
    if(config->gpt_clk_src == GPT_CLK_SRC_OCS)gpt_base->CR |= (1U << 10); // Set EN_24M bit
    gpt_base->SR |= (0x3fU << 0); // Clear the flag
    gpt_base->CR |= (1U << 1); // Set ENMOD
    gpt_base->CR |= (config->gpt_mode << 9); // Set the GPT mode(restart/freerunning)
    gpt_base->PR = _prescaler; // Set the prescaler value
}

void gpt_ocm_config(GPT_Type *gpt_base, GPT_OCM_CONFIG_TypeDef *config)
{
    gpt_base->CR |= ((config->ocm_mode_1 & 0x7U) << 20) |  \
                    ((config->ocm_mode_2 & 0x7U) << 23) |  \
                    ((config->ocm_mode_3 & 0x7U) << 26);
    if(config->ocm_mode_1)gpt_base->CR |= (1U << 29); // Connect the OCM1 pin
    if(config->ocm_mode_2)gpt_base->CR |= (1U << 30); // Connect the OCM2 pin
    if(config->ocm_mode_3)gpt_base->CR |= (1U << 31); // Connect the OCM3 pin
    gpt_base->OCR[0] = (config->compare_value_1 - 1); // Set the compare value
    gpt_base->OCR[1] = (config->compare_value_2 - 1); // Set the compare value
    gpt_base->OCR[2] = (config->compare_value_3 - 1); // Set the compare value
}

void gpt_icm_config(GPT_Type *gpt_base, GPT_ICM_CONFIG_TypeDef *config)
{
    gpt_base->CR |= (config->icm_mode_1 << 16) |  \
                    (config->icm_mode_2 << 18);
}

/******************************test*********************************/
void gpt1_irq_handler(uint32_t irq_number, void *parameter)
{
    if(GPT1->SR & (1U << 0))
    {
        GPT1->SR |= (1U << 0);
        led_toggle();
    }
}