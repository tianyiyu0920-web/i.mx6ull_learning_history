#include "lcdrgb.h"
#include "delay.h"

uint32_t display_buff_0[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE] = {0};
uint32_t display_buff_1[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE] = {0};

void lcdrgb_init()
{
    //display_buff_init(display_buff_0, 0, 0, 0);
    lcdrgb_io_init();
    lcdrgb_clk_init();
    /* soft reset */
    LCDIF->CTRL_SET = (1U << 31);
    delay_ms(10);
    /* clear 31:30bit LCDIF_CTRL */
    LCDIF->CTRL_CLR = (1U << 31);
    while(LCDIF->CTRL & (1U << 31));

    LCDIF->CTRL_CLR = (1U << 30);
    while(LCDIF->CTRL & (1U << 30));

    LCDIF->CTRL |= (1U << 5);   // enable bus_master_mode
    LCDIF->CTRL |= (3U << 8);   // word_length=24bit
    LCDIF->CTRL |= (3U << 10);  // lcd_databus_width=24bit
    LCDIF->CTRL |= (1U << 17) | (1U << 19); //enable dotclk_mode
    LCDIF->CTRL1 = 0;
    LCDIF->CTRL1 |= (0x7U << 16);   // byte_packing_format 24bit valid(r:8bit; g:8bit; b:8bit)
    LCDIF->CTRL2 = 0;
    LCDIF->CTRL2 |= (1U << 21);     // 2 outstanding transactions
    LCDIF->CTRL2 |= (1U << 9);      // convert the incoming data to the RGB format
    LCDIF->CTRL2 |= (1U << 4);      // max valid 24 bit data will be packed into the 32-bit word(1 for 18/24-bit databus)
    LCDIF->TRANSFER_COUNT = ((LCDRGB_VERTICAL_SIZE & 0xffff) << 16) | (LCDRGB_HORIZONTAL_SIZE & 0xffff);    // set the height and width
    LCDIF->CUR_BUF = (uint32_t)display_buff_0;
    LCDIF->NEXT_BUF = (uint32_t)display_buff_0;
    LCDIF->VDCTRL0 = 0;
    LCDIF->VDCTRL0 |= (LCDRGB_VSPW & 0xffff);   // set the VSYNC_PULSE_WIDTH
    LCDIF->VDCTRL0 |= (1U << 20) | (1U << 21);  // set the VSYNC_PULSE_UNIT VSYNC_PERIOD_UNIT
                                                // in terms of complete horizontal lines
    LCDIF->VDCTRL0 |= (1U << 24) | (1U << 25) | (1U << 28);  // enable signal high; dotclk rising_edge; HSYNC low; VSYNC low;
                                                // enable enable_signal; VSYNC_pad output mode           
    LCDIF->VDCTRL1 = (uint32_t)(LCDRGB_VERTICAL_SIZE + LCDRGB_VSPW + LCDRGB_VBP + LCDRGB_VFP);
    LCDIF->VDCTRL2 = ((LCDRGB_HSPW & 0x3fff) << 18) | ((LCDRGB_HORIZONTAL_SIZE + LCDRGB_HSPW + LCDRGB_HBP + LCDRGB_HFP) & 0x3ffff);
    /* configure the VSYNC HSYNC wait count; VSYNC_ONLY(bit 28) must be 0 for dotclk; MUX_SYNC_SIGNALS(bit 29)=0 */
    LCDIF->VDCTRL3 = ((LCDRGB_VSPW + LCDRGB_VBP) & 0xffff) | (((LCDRGB_HSPW + LCDRGB_HBP) & 0xfff) << 16);
    /* configure total display clock on horizontal line that carry valid data */
    LCDIF->VDCTRL4 = (LCDRGB_HORIZONTAL_SIZE & 0xffff) | (1U << 18);
    ELCDIF_RUN();
}

void lcdrgb_clk_init(void)
{
    /* lcd clk max_frquency 31Mhz set the LCDIF1_CLK_ROOT 960/(2*1*8*2)=30Mhz*/
    CCM_ANALOG->PLL_VIDEO_NUM = 0;
    CCM_ANALOG->PLL_VIDEO_DENOM = 1;
    uint32_t reg = CCM_ANALOG->PLL_VIDEO;
    reg &= ~((3U << 19) | (1U << 12) | (1U << 16) | (0x7fU << 0));
    reg |= (1U << 13) | (1U << 19) | (40U << 0);    // pll5=24Mhz * 40=960Mhz, pst_div=/2 -> 480Mhz enable pll_video
    CCM_ANALOG->PLL_VIDEO = reg;
    while((CCM_ANALOG->PLL_VIDEO & (1U << 31)) == 0);   // wait pll_video lock

    reg = CCM_ANALOG->MISC2;
    reg &= ~(3U << 30);
    reg |= (0U << 30);      // pll_video POST_DIV_SELECT=1;
    CCM_ANALOG->MISC2 = reg;

    reg = CCM->CSCDR2;
    reg &= ~((7U << 15) | (7U << 9) | (7U << 12));
    reg |= (7U << 12) | (2U << 15);     // Pre-divider for lcdif1 clock=8
    CCM->CSCDR2 = reg;
    reg = CCM->CBCMR;
    reg &= ~(7U << 23);
    reg |= (1U << 23);      // Post-divider for LCDIF1 clock=2
    CCM->CBCMR = reg;
}

void lcdrgb_io_init(void)
{
    IOMUXC_SetPinMux(IOMUXC_LCD_CLK_LCDIF_CLK, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_ENABLE_LCDIF_ENABLE, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_HSYNC_LCDIF_HSYNC, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_VSYNC_LCDIF_VSYNC, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA00_LCDIF_DATA00, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA01_LCDIF_DATA01, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA02_LCDIF_DATA02, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA03_LCDIF_DATA03, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA04_LCDIF_DATA04, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA05_LCDIF_DATA05, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA06_LCDIF_DATA06, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA07_LCDIF_DATA07, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA08_LCDIF_DATA08, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA09_LCDIF_DATA09, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA10_LCDIF_DATA10, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA11_LCDIF_DATA11, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA12_LCDIF_DATA12, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA13_LCDIF_DATA13, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA14_LCDIF_DATA14, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA15_LCDIF_DATA15, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA16_LCDIF_DATA16, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA17_LCDIF_DATA17, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA18_LCDIF_DATA18, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA19_LCDIF_DATA19, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA20_LCDIF_DATA20, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA21_LCDIF_DATA21, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA22_LCDIF_DATA22, 0);
    IOMUXC_SetPinMux(IOMUXC_LCD_DATA23_LCDIF_DATA23, 0);
    
    IOMUXC_SetPinConfig(IOMUXC_LCD_CLK_LCDIF_CLK, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_ENABLE_LCDIF_ENABLE, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_HSYNC_LCDIF_HSYNC, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_VSYNC_LCDIF_VSYNC, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA00_LCDIF_DATA00, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA01_LCDIF_DATA01, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA02_LCDIF_DATA02, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA03_LCDIF_DATA03, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA04_LCDIF_DATA04, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA05_LCDIF_DATA05, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA06_LCDIF_DATA06, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA07_LCDIF_DATA07, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA08_LCDIF_DATA08, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA09_LCDIF_DATA09, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA10_LCDIF_DATA10, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA11_LCDIF_DATA11, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA12_LCDIF_DATA12, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA13_LCDIF_DATA13, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA14_LCDIF_DATA14, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA15_LCDIF_DATA15, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA16_LCDIF_DATA16, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA17_LCDIF_DATA17, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA18_LCDIF_DATA18, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA19_LCDIF_DATA19, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA20_LCDIF_DATA20, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA21_LCDIF_DATA21, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA22_LCDIF_DATA22, 0xb9);
    IOMUXC_SetPinConfig(IOMUXC_LCD_DATA23_LCDIF_DATA23, 0xb9);
    /* congifure the backlight_pwm pin */
    IOMUXC_SetPinMux(IOMUXC_GPIO1_IO08_GPIO1_IO08, 0);
    IOMUXC_SetPinConfig(IOMUXC_GPIO1_IO08_GPIO1_IO08, 0x10b0);
    GPIO1->GDIR |= (1 << 8);
    GPIO1->DR   |= (1 << 8);
}

void display_buff_init(uint32_t display_buff[LCDRGB_VERTICAL_SIZE][LCDRGB_HORIZONTAL_SIZE], uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t pixel_color = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
    for(uint32_t i=0;i<LCDRGB_VERTICAL_SIZE;i++)
    {
        for(uint32_t j=0;j<LCDRGB_HORIZONTAL_SIZE;j++)
        {
            display_buff[i][j] = pixel_color;
        }
    }
}