#include "systick.h"
#include "epit.h"

static volatile uint32_t Systick = 0;

void systick_init(void)
{
    epit_init(EPIT1, 66, 1000); /* 1ms */
    GIC_EnableIRQ(EPIT1_IRQn);
    epit_enable_interrupt(EPIT1);
}

void epit1_irq_handler(uint32_t irq_number, void *parameter)
{
    Systick++;
    epit_clear_interrupt_flag(EPIT1);
}

uint32_t get_tick(void)
{
    return Systick;
}