#ifndef __BSP_AP3216C_H
#define __BSP_AP3216C_H
#include "main.h"

#define AP3216C_ADD         0X1EU
#define AP3216C_SYSTEMCONG	0x00U	/* 配置寄存器 			*/
#define AP3216C_INTSTATUS	0X01U	/* 中断状态寄存器 			*/
#define AP3216C_INTCLEAR	0X02U	/* 中断清除寄存器 			*/
#define AP3216C_IRDATALOW	0x0AU	/* IR数据低字节 			*/
#define AP3216C_IRDATAHIGH	0x0BU	/* IR数据高字节 			*/
#define AP3216C_ALSDATALOW	0x0CU	/* ALS数据低字节 		*/
#define AP3216C_ALSDATAHIGH	0X0DU	/* ALS数据高字节			*/
#define AP3216C_PSDATALOW	0X0EU	/* PS数据低字节 			*/
#define AP3216C_PSDATAHIGH	0X0FU   /* PS数据高字节 			*/

int8_t ap3216c_init(void);
uint16_t ap3216c_read_ALS(void);

#endif
