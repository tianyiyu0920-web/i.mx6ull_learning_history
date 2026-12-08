#include "lcdrgb_api.h"
#include "lcdrgb.h"
#include "font.h"
#include "vsprintf.h"

void lcdrgb_write_char(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                       uint16_t *x, uint16_t *y, char c, uint32_t color)
{
    if (c == '\r')
    {
        *x = 0;
        return;
    }
    if (c == '\n')
    {
        *x = 0;
        if (*y < 14)
        {
            *y = *y + 1;
        }
        return;
    }
    if(*x >= 50 || *y >= 15)return;
    uint8_t ascii_num = c - ' ';
    if(ascii_num > 94)return;
    uint16_t x_pixel = (*x) * 16;
    uint16_t y_pixel = (*y) * 32;
    uint16_t _y_pixel = y_pixel;
    for(uint8_t i=0;i<64;i++)
    {
        uint8_t ascii_data = asc2_3216[ascii_num][i];
        for(uint8_t j=0;j<8;j++)
        {
            if(ascii_data & 0x80)lcdrgb_draw_point(layer_buff, x_pixel, _y_pixel, color);
            else lcdrgb_draw_point(layer_buff, x_pixel, _y_pixel, 0U);
            _y_pixel ++;
            ascii_data <<= 1;
            if((_y_pixel - y_pixel) == 32)
            {
                _y_pixel = y_pixel;
                x_pixel ++;
            }
        }
    }
    *x = *x + 1;
    if(*x == 50)
    {
        *x = 0;
        *y = *y + 1;
    }
}

void lcdrgb_write_string(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                       uint16_t *x, uint16_t *y, char *c, uint32_t color)
{
    char *_c = c;
    while(*_c != '\0')
    {
        lcdrgb_write_char(layer_buff, x, y, *_c, color);
        _c ++;
    }
}

void lcdrgb_write_number_dec(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                             uint16_t *x, uint16_t *y, int32_t num, uint32_t color)
{
    char string[20] = {0};
    sprintf(string, "%d", num);
    lcdrgb_write_string(layer_buff, x, y, string, color);
}

void lcdrgb_write_number_hex(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                             uint16_t *x, uint16_t *y, int32_t num, uint32_t color)
{
    char string[20] = {0};
    sprintf(string, "0x%x", num);
    lcdrgb_write_string(layer_buff, x, y, string, color);
}

void lcdrgb_write_number_float(uint32_t layer_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE],
                               uint16_t *x, uint16_t *y, float num, uint8_t decimals, uint32_t color)
{
    char string[32];
    int pos = 0;

    if (decimals > 6)
    {
        decimals = 6;   /* 限制最大小数位，防止 uint32_t 缩放溢出 */
    }

    /* 1. 单独处理负号，避免 -0.25 拆出整数 0 时丢失负号 */
    if (num < 0.0f)
    {
        string[pos++] = '-';
        num = -num;
    }

    /* 2. 计算缩放倍数 */
    uint32_t scale = 1;
    for (uint8_t i = 0; i < decimals; i++)
    {
        scale *= 10;
    }

    /* 3. 拆分整数与小数，并做四舍五入进位处理 */
    uint32_t int_part = (uint32_t)num;
    uint32_t frac_part = (uint32_t)((num - (float)int_part) * (float)scale + 0.5f);
    if (frac_part >= scale)
    {
        frac_part -= scale;
        int_part++;
    }

    /* 4. 格式化整数部分（只依赖基础 %u） */
    pos += sprintf(&string[pos], "%u", int_part);

    /* 5. 按位填充小数部分（自动补前导 0，如 12.05 不会变成 12.5） */
    if (decimals > 0)
    {
        string[pos++] = '.';
        for (int i = decimals - 1; i >= 0; i--)
        {
            string[pos + i] = '0' + (frac_part % 10);
            frac_part /= 10;
        }
        pos += decimals;
    }
    string[pos] = '\0';

    lcdrgb_write_string(layer_buff, x, y, string, color);
}