#ifndef __BSD_LCDRGB_H
#define __BSD_LCDRGB_H
#include "main.h"

#define LCDRGB_HORIZONTAL_SIZE      800
#define LCDRGB_VERTICAL_SIZE        480
#define LCDRGB_HSPW                 48
#define LCDRGB_HBP                  88
#define LCDRGB_HFP                  40
#define LCDRGB_VSPW                 3
#define LCDRGB_VBP                  32
#define LCDRGB_VFP                  13


#define ELCDIF_RUN()  \
do{LCDIF->CTRL_SET = (1U << 0);}while(0)

#define ELCDIF_STOP() \
do{LCDIF->CTRL_CLR = (1U << 0);}while(0)

extern uint32_t display_buff_0[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE];

void lcdrgb_io_init(void);
void lcdrgb_clk_init(void);
void lcdrgb_init(void);
void display_buff_init(uint32_t display_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE], 
                       uint8_t r, uint8_t g, uint8_t b);

#endif
