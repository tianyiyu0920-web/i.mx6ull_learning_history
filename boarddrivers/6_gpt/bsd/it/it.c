#include "it.h"

static uint32_t irqNesting = 0;

irq_handler_struct irq_table[NUMBER_OF_INT_VECTORS] = {0};

void default_irq_handler(uint32_t irq_number, void *context)
{
    while(1);
}

void irq_handler_register(uint32_t irq_number, _irq_handler handler, void *parameter)
{
    irq_table[irq_number].irq_handler = handler;
    irq_table[irq_number].parameter = parameter;
}

void irq_table_init(void)
{
    for(uint32_t i = 0; i < NUMBER_OF_INT_VECTORS; i++)
    {
        irq_handler_register(i, default_irq_handler, NULL);
    }
}

void system_irq_handler(uint32_t giccIar)
{
    uint32_t irq_num = (giccIar & 0x3FFU);
    if(irq_num >= NUMBER_OF_INT_VECTORS)return;
    irqNesting ++;
    irq_table[irq_num].irq_handler(irq_num, irq_table[irq_num].parameter);
    irqNesting --;

}

void it_init()
{
    irqNesting = 0;
    GIC_Init();
    irq_table_init();
}