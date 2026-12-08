#include "clk.h"

void CLK_Enable(void)
{
    CCM->CCGR0 = 0xffffffff;
    CCM->CCGR1 = 0xffffffff;
    CCM->CCGR2 = 0xffffffff;
    CCM->CCGR3 = 0xffffffff;
    CCM->CCGR4 = 0xffffffff;
    CCM->CCGR5 = 0xffffffff;
    CCM->CCGR6 = 0xffffffff;
}


void CLK_Config(void)
{
    /* 配置System时钟 Configure ARM core clock (pll1_sw_clk) */
    if((CCM->CCSR & (1U << 2)) == 0)   /* 判断System时钟源是否为step_clk Check if pll1_sw_clk is currently sourced from pll1_main_clk */
    {
        CCM->CCSR &= ~(1U << 8);     /* 配置step_clk时钟源为osc_clk Select osc_clk (24 MHz) as the source for step_clk */
        CCM->CCSR |= (1U << 2);      /* 配置System时钟源为step_clk  Switch pll1_sw_clk to step_clk */
    }
    /*  配置pll1_main_clk时钟频率为1056Mhz Fout = Fin * div_select/2.0 
        Configure pll1_main_clk to 1056 MHz */
    uint32_t reg = CCM_ANALOG->PLL_ARM;
    reg &= ~((1U << 16) | (1U << 12) | 0x7F);  /* Clear BYPASS、POWERDOWN DIV_SELECT */
    reg |= ((1U << 13) | (88U << 0));
    CCM_ANALOG->PLL_ARM = reg;
    while(!(CCM_ANALOG->PLL_ARM & (1U << 31)));      /* 等待pll1_main_clk稳定 Wait for PLL1 to lock */
    /* 配置ARM_CLK_ROOT分频系数为2 
       Set ARM_CLK_ROOT divider (ARM_PODF) to 2 (528 MHz) */
    reg = CCM->CACRR;
    reg &= ~(0x7);
    reg |= (0x1);
    CCM->CACRR = reg;
    while(CCM->CDHIPR & (1U << 16));     /* 等待ARM_CLK_ROOT稳定 Wait for ARM_PODF handshake to complete */
    CCM->CCSR &= ~(1U << 2);             /* 配置System时钟源为pll1_main_clk Switch pll1_sw_clk back to pll1_main_clk */

    /* Configure PLL2 PLL3 PFD PLL2_PFD0=352Mhz PLL2_PFD1=594Mhz PLL2_PFD2=400Mhz PLL2_PFD3=297Mhz
                               PLL3_PFD0=720Mhz PLL3_PFD1=540Mhz PLL3_PFD2=508.4Mhz PLL3_PFD3=454.7Mhz */
    CCM_ANALOG->PFD_528 = ((32U << 24) | (24U << 16) | (16U << 8) | (27U << 0));
    CCM_ANALOG->PFD_480 = ((19U << 24) | (17U << 16) | (16U << 8) | (12U << 0));

    /* Configure PER AXI AHB IPG PER_CLK */
    /* PER_CLK=PLL2_PFD2*/
    reg = CCM->CBCMR;
    reg &= ~(0x3 << 18);
    reg |= (0x1 << 18);
    CCM->CBCMR = reg;
    
    CCM->CBCDR &= ~(1U << 25);
    while(CCM->CDHIPR & (1U << 5));

    /* Configure AHB IPG_CLK divider and check AHB divider handshake */
    reg = CCM->CBCDR;
    reg &= ~(0x1f << 8);
    reg |= ((1U << 8) | (2U << 10));    /* AHB div=3; IPG div=2 */
    CCM->CBCDR = reg;
    while(CCM->CDHIPR & (1U << 1));

    /* Configure PER_CLK src and divider*/
    reg = CCM->CSCMR1;
    reg &= ~(0x7f);
    CCM->CSCMR1 = reg;
}