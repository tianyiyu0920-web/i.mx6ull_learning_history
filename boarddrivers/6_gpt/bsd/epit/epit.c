#include "epit.h"
#include "it.h"

__WEAK void epit1_irq_handler(uint32_t irq_number, void *parameter);
__WEAK void epit2_irq_handler(uint32_t irq_number, void *parameter);

void epit_init(EPIT_Type *epit_base, uint32_t prescaler, uint32_t reload)
{
    uint32_t _prescaler = prescaler - 1;
    if(_prescaler > 4095)_prescaler = 4095;
    uint32_t _reload = reload -1;
    uint32_t reg = 0;
    /* disable EPIT */
    epit_base->CR &= ~(1U << 0);
    /* Configure EPIT */
    reg = epit_base->CR;
    reg &= ~(0x33cfffeU << 0);
    reg |= (_prescaler << 4); /* set prescaler */
    reg |= (0x1U << 24); /* set clock source to IPG 66Mhz */
    reg |= (1U << 21) | (1U << 19) | (1U << 18); /* enable EPIT in stop_wait_debug mode */
    reg |= (1U << 1) | (1U << 3); /* set EPIT set-and-forget mode compare epit mode */
    epit_base->CR = reg;
    
    epit_base->LR = _reload; /* set reload value */
    epit_base->SR = 0; /* clear status register */
    epit_base->CMPR = 0; /* set compare value to 0 */
    epit_base->CR |= (1U << 0); /* enable EPIT */

    if(epit_base == EPIT1)irq_handler_register(EPIT1_IRQn, epit1_irq_handler, NULL);
    else if(epit_base == EPIT2)irq_handler_register(EPIT2_IRQn, epit2_irq_handler, NULL);
}

void epit_clear_interrupt_flag(EPIT_Type *epit_base)
{
    epit_base->SR |= (1U << 0); /* clear status register */
}

void epit_enable_interrupt(EPIT_Type *epit_base)
{
    epit_base->CR |= (1U << 2); /* enable interrupt */
}

__WEAK void epit1_irq_handler(uint32_t irq_number, void *parameter)
{
    while(1);
}

__WEAK void epit2_irq_handler(uint32_t irq_number, void *parameter)
{
    while(1);
}