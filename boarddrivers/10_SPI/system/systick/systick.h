#ifndef __SYSTICK_H
#define __SYSTICK_H
#include "main.h"

void systick_init(void);
uint32_t get_tick(void);
void epit1_irq_handler(uint32_t irq_number, void *parameter);

#endif
