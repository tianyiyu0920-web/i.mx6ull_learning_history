#include "systick.h"
#include "epit.h"
#include "it.h"

static volatile uint32_t Systick = 0;

void systick_init(void)
{
    epit_init(66, 1000); /* 1ms */
    irq_handler_register(EPIT1_IRQn, epit1_irq_handler, (void*)NULL);
    epit_enable_interrupt();
}

void epit1_irq_handler(uint32_t irq_number, void *parameter)
{
    Systick++;
    epit_clear_interrupt_flag();
}

uint32_t get_tick(void)
{
    return Systick;
}