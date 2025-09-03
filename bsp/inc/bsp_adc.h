/*!
  * @file ..\bsp\bsp_adc.c
  * @brief 初始化adc模块，配置ADC通道
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-31
  */
#ifndef __BSP_ADC_H__
#define __BSP_ADC_H__

#include "hc32_ddl.h"

#define  MAX_RE_AD   256
#define  MAX_LINE    16
#define  MAX_OVERLOAD_BUFF  10
#define  MAX_AllVALUE_BUFF  16
void AdcInit(void);
uint16_t AdcGetConvertVal(uint8_t channel);


#endif  /*! __BSP_ADC_H__ */

/************************ (C) COPYRIGHT JYW *********END OF FILE****/

