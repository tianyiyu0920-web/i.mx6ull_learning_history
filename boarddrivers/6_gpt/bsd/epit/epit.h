#ifndef __BSD_EPIT_H
#define __BSD_EPIT_H
#include "main.h"

void epit_init(EPIT_Type *epit_base, uint32_t prescaler, uint32_t reload);
void epit_clear_interrupt_flag(EPIT_Type *epit_base);
void epit_enable_interrupt(EPIT_Type *epit_base);

#endif
