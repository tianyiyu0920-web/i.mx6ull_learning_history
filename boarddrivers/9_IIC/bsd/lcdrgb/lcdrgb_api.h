#ifndef __BSP_LCDRGB_API_H
#define __BSP_LCDRGB_API_H
#include "main.h"
#include "lcdrgb.h"

static inline void lcdrgb_draw_point(uint32_t display_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE], 
                                     uint16_t x, uint16_t y, uint32_t color)
{
    display_buff[y][x] = color;
}

void lcdrgb_write_char(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                       uint16_t *x, uint16_t *y, char c, uint32_t color);
void lcdrgb_write_string(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                       uint16_t *x, uint16_t *y, char *c, uint32_t color);
void lcdrgb_write_number_dec(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                             uint16_t *x, uint16_t *y, int32_t num, uint32_t color);
void lcdrgb_write_number_hex(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                             uint16_t *x, uint16_t *y, int32_t num, uint32_t color);
void lcdrgb_write_number_float(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                             uint16_t *x, uint16_t *y, float num, uint8_t decimals, uint32_t color);

#endif
