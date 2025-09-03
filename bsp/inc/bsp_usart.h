/*!
  * @file ..\bsp\inc\bsp_usart.h
  * @brief 定义并初始化使用用到的定时器
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-31
  */
#ifndef __BSP_USART_H__
#define __BSP_USART_H__

#include "hc32_ddl.h"


/* USART channel definition */
#define USART_CH                        (M4_USART3)

/* USART baudrate definition */
#define USART_BAUDRATE                  (115200ul)

void Uart3Config(void);

void Usart3Config(void);
void UsartConfig(void);

#define   ROUTE_USART      (M4_USART2)


struct uart_send_stru
{
    uint8_t *pTxBuf;
    uint16_t TxBufSize;
    __IO uint16_t TxWrite;
    __IO uint16_t TxRead;
    __IO uint16_t TxCnt;
};
#endif	/*! __BSP_USART_H__ */

/************************ (C) COPYRIGHT JYW *********END OF FILE****/
