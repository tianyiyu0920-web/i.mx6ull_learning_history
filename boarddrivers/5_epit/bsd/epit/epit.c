#include "epit.h"
#include "it.h"

void epit_init(uint32_t prescaler, uint32_t reload)
{
    uint32_t _prescaler = prescaler - 1;
    uint32_t _reload = reload -1;
    uint32_t reg = 0;
    /* disable EPIT1 */
    EPIT1->CR &= ~(1U << 0);
    /*Configure EPIT1*/
    reg = EPIT1->CR;
    reg &= ~(0x33cfffeU << 0);
    reg |= (_prescaler << 4); /* set prescaler */
    reg |= (0x1U << 24); /* set clock source to IPG 66Mhz */
    reg |= (1U << 21) | (1U << 19) | (1U << 18); /* enable EPIT in stop_wait_debug mode */
    reg |= (1U << 1) | (1U << 3); /* set EPIT set-and-forget mode compare epit mode */
    EPIT1->CR = reg;
    
    EPIT1->LR = _reload; /* set reload value */
    EPIT1->SR = 0; /* clear status register */
    EPIT1->CMPR = 0; /* set compare value to 0 */
    EPIT1->CR |= (1U << 0); /* enable EPIT1 */

    irq_handler_register(EPIT1_IRQn, epit1_irq_handler, NULL);
}

void epit_clear_interrupt_flag(void)
{
    EPIT1->SR |= (1U << 0); /* clear status register */
}

void epit_enable_interrupt(void)
{
    EPIT1->CR |= (1U << 2); /* enable interrupt */
    GIC_EnableIRQ(EPIT1_IRQn); /* enable GIC interrupt */
}

__WEAK void epit1_irq_handler(uint32_t irq_number, void *parameter)
{
    while(1);
}