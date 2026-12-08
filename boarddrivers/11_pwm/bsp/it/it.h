#ifndef     __BSP_IT_H
#define     __BSP_IT_H
#include "main.h"

typedef void (*_irq_handler)(uint32_t irq_number, void *context);

typedef struct _irq_handler_struct
{
    _irq_handler irq_handler;
    void *parameter;
}irq_handler_struct;

void it_init();
void irq_handler_register(uint32_t irq_number, _irq_handler handler, void *parameter);

#endif
 