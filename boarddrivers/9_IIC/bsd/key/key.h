#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "main.h"

#define KEY_0 (1 << 0)

void key_init(void);
uint8_t key_scan(void);

#endif // !__BSP_KEY_H
