#ifndef __BSD_EPIT_H
#define __BSD_EPIT_H
#include "main.h"

void epit_init(uint32_t prescaler, uint32_t reload);
void epit_clear_interrupt_flag(void);
void epit_enable_interrupt(void);

#endif
