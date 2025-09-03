/*!
  * @file ..\bsp\Inc\bsp.h
  * @brief 硬件底层驱动程序的主文件，Borad Surport Packet
  * @details 初始化系统外设
  * @author code
  * @version v1.0
  * @date 2021-07-09
  */
#ifndef __BSP_H__
#define __BSP_H__


#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "bsp_adc.h"
#include "bsp_gpio.h"
#include "bsp_time.h"
#include "bsp_usart.h"
 
#define ERROR_HANDLER()         ErrorHandler(__FILE__, __LINE__)



/* 提供外部C文件调用函数 */
void BspInit(void);
void ClkInit(void);
void ErrorHandler(char *file, uint32_t line);
void PortInitOld(void);


#endif	/* __BSP_H__ */

/*************************** End of file ****************************/
