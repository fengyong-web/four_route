/*!
  * @file ..\bsp\inc\bsp_usart.h
  * @brief 定义并初始化使用用到的串口
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-31
  */

#include "bsp_usart.h"
struct uart_send_stru UartTx;
static en_result_t SetUartBaudrate(M4_USART_TypeDef *USARTx, uint32_t u32Baudrate);

#define USART_RX_PORT                   (PortC)
#define USART_RX_PIN                    (Pin13)

/* USART TX Port/Pin definition */
#define USART_TX_PORT                   (PortH)
#define USART_TX_PIN                    (Pin02)

#define USART_RX_FUNC                   (Func_Usart3_Rx)
#define USART_TX_FUNC                   (Func_Usart3_Tx)


/*!
  * @brief Configure Usart peripheral function
  * @param None
  * @retval None
  */
void Usart3Config(void)
{
    en_result_t enRet = Ok;

    /*! Enable peripheral clock */
    M4_MSTP->FCG1 &= ~(1 << 26);    ///< 使能UART3时钟

    /*! Initialize UART */
    /* 设置默认值 */
    M4_USART3->CR1 = (uint32_t)0x80000000ul;
    M4_USART3->CR2 = (uint32_t)0x00000000ul;
    M4_USART3->CR3 = (uint32_t)0x00000000ul;
    M4_USART3->BRR = (uint32_t)0x0000FF00ul;
    M4_USART3->PR = (uint32_t)0x00000000ul;
    M4_USART3->CR1_f.MS = 0u;   ///< UART模式
    M4_USART3->PR_f.PSC = 0u;   ///< PCLK/1
    M4_USART3->CR1_f.M = 0u;    ///< 8Bit模式
    M4_USART3->CR1_f.ML = 0u;
    M4_USART3->CR2_f.STOP = 0u; ///< 1个停止位
    M4_USART3->CR2_f.CLKC = 0u;
    M4_USART3->CR1_f.PCE = 0u;  ///< 无奇偶校验
    M4_USART3->CR1_f.SBS = 1u;  ///< 下降沿检测起始位
    M4_USART3->CR1_f.OVER8 = 1u;    ///< 8位过采样
    M4_USART3->CR1_f.FBME = 1u;    ///<打开小数



    /* Set baudrate */
    enRet = SetUartBaudrate(M4_USART3, USART_BAUDRATE);
    if (enRet != Ok)
    {
        while (1)
        {
        }
    }
    /*! 接收中断配置，分配000号中断 */
    if (0x1FFu == M4_INTC->SEL0_f.INTSEL)
    {
        M4_INTC->SEL0_f.INTSEL = INT_USART3_RI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int000_IRQn);
    NVIC_SetPriority(Int000_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int000_IRQn);

    //20220609
    if (0x1FFu == M4_INTC->SEL4_f.INTSEL)
    {
        M4_INTC->SEL4_f.INTSEL = INT_USART3_RTO;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int004_IRQn);
    NVIC_SetPriority(Int004_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int004_IRQn);

    M4_USART3->CR1_f.CRTOF = 1;     ///< UART TIMEOUT RTOF标志位清零
    M4_USART3->CR1_f.RTOE = 1;      ///< 使能UART TIMEOUT功能
    M4_USART3->CR1_f.RTOIE = 1;     ///< 使能UART TIMEOUT中断

    /*! Timer0_2通道A配置 */
    M4_MSTP->FCG2 &= ~(1u << 1);    ///< Timer0_2功能使能
    M4_TMR02->BCONR_f.CSTA = 0;
    M4_TMR02->CNTAR_f.CNTA = 0;
    M4_TMR02->BCONR &= 0xFFFF0000ul;
    M4_TMR02->BCONR_f.SYNCLKA = 0u; ///< PCLK1时钟源
    M4_TMR02->BCONR_f.CKDIVA = 6u;  ///< 64分频
    M4_TMR02->CMPAR_f.CMPA = 304u*100/64;  ///< 匹配值 0.304ms超时
    M4_TMR02->BCONR_f.SYNSA = 0u;   ///< 同步时钟
    M4_TMR02->BCONR_f.HCLEA = 1;
    M4_TMR02->BCONR_f.HSTAA = 1;




    /*! 发送完成中断配置，分配009号中断 */
    if (0x1FFu == M4_INTC->SEL9_f.INTSEL)
    {
        M4_INTC->SEL9_f.INTSEL = INT_USART3_TCI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int009_IRQn);
    NVIC_SetPriority(Int009_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int009_IRQn);





    /*! 接收错误中断配置，分配01号中断 */
    if (0x1FFu == M4_INTC->SEL1_f.INTSEL)
    {
        M4_INTC->SEL1_f.INTSEL = INT_USART3_EI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int001_IRQn);
    NVIC_SetPriority(Int001_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int001_IRQn);

		
    /*! Enable RX && TX function */
    M4_USART3->CR1_f.RE = Enable;   ///< 接收使能
    M4_USART3->CR1_f.RIE = Enable;  ///< 接收中断使能
    M4_USART3->CR1_f.TE = Enable;   ///< 发送使能

		

//	M4_USART3->CR1_f.RTOE = 1; //20200608
//	M4_USART3->CR1_f.RTOIE = 1;

}

void UsartConfig(void)
{
    en_result_t enRet = Ok;

    /*! Enable peripheral clock */
    M4_MSTP->FCG1 &= ~(1 << 25);    ///< 使能UART3时钟

    /*! Initialize UART */
    /* 设置默认值 */
    ROUTE_USART->CR1 = (uint32_t)0x80000000ul;
    ROUTE_USART->CR2 = (uint32_t)0x00000000ul;
    ROUTE_USART->CR3 = (uint32_t)0x00000000ul;
    ROUTE_USART->BRR = (uint32_t)0x0000FF00ul;
    ROUTE_USART->PR = (uint32_t)0x00000000ul;
    ROUTE_USART->CR1_f.MS = 0u;   ///< UART模式
    ROUTE_USART->PR_f.PSC = 0u;   ///< PCLK/1
    ROUTE_USART->CR1_f.M = 0u;    ///< 8Bit模式
    ROUTE_USART->CR1_f.ML = 0u;
    ROUTE_USART->CR2_f.STOP = 0u; ///< 1个停止位
    ROUTE_USART->CR2_f.CLKC = 0u;
    ROUTE_USART->CR1_f.PCE = 0u;  ///< 无奇偶校验
    ROUTE_USART->CR1_f.SBS = 1u;  ///< 下降沿检测起始位
    ROUTE_USART->CR1_f.OVER8 = 1u;    ///< 8位过采样
    ROUTE_USART->CR1_f.FBME = 1u;    ///<打开小数



    /* Set baudrate */
    enRet = SetUartBaudrate(ROUTE_USART, USART_BAUDRATE);
    if (enRet != Ok)
    {
        while (1)
        {
        }
    }
    /*! 接收中断配置，分配000号中断 */
    if (0x1FFu == M4_INTC->SEL0_f.INTSEL)
    {
        M4_INTC->SEL0_f.INTSEL = INT_USART2_RI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int000_IRQn);
    NVIC_SetPriority(Int000_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int000_IRQn);

//    //20220609
//    if (0x1FFu == M4_INTC->SEL4_f.INTSEL)
//    {
//        M4_INTC->SEL4_f.INTSEL = INT_USART2_RTO;  ///< 中断向量注册绑定
//    }
//    /*! NVIC设置 */
//    NVIC_ClearPendingIRQ(Int004_IRQn);
//    NVIC_SetPriority(Int004_IRQn, DDL_IRQ_PRIORITY_13);
//    NVIC_EnableIRQ(Int004_IRQn);

//    ROUTE_USART->CR1_f.CRTOF = 1;     ///< UART TIMEOUT RTOF标志位清零
//    ROUTE_USART->CR1_f.RTOE = 1;      ///< 使能UART TIMEOUT功能
//    ROUTE_USART->CR1_f.RTOIE = 1;     ///< 使能UART TIMEOUT中断

//如果		
/*
TIMEOUT 计数器采用 Timer0 模块的计数器，具体对应关系如下：
USART1：Timer0 Unit1 A 通道
USART2：Timer0 Unit1 B 通道
USART3：Timer0 Unit2 A 通道
USART4：Timer0 Unit2 B 通道
*/		
    /*! Timer0_2通道A配置 */
//    M4_MSTP->FCG2 &= ~(1u << 1);    ///< Timer0_2功能使能
//    M4_TMR02->BCONR_f.CSTA = 0;
//    M4_TMR02->CNTAR_f.CNTA = 0;
//    M4_TMR02->BCONR &= 0xFFFF0000ul;
//    M4_TMR02->BCONR_f.SYNCLKA = 0u; ///< PCLK1时钟源
//    M4_TMR02->BCONR_f.CKDIVA = 6u;  ///< 64分频
//    M4_TMR02->CMPAR_f.CMPA = 304u*100/64;  ///< 匹配值 0.304ms超时
//    M4_TMR02->BCONR_f.SYNSA = 0u;   ///< 同步时钟
//    M4_TMR02->BCONR_f.HCLEA = 1;
//    M4_TMR02->BCONR_f.HSTAA = 1;

//超时中断关掉，否则因为必须要使用timer01，和其他又冲突了


    /*! 发送完成中断配置，分配009号中断 */
    if (0x1FFu == M4_INTC->SEL9_f.INTSEL)
    {
        M4_INTC->SEL9_f.INTSEL = INT_USART2_TCI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int009_IRQn);
    NVIC_SetPriority(Int009_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int009_IRQn);





    /*! 接收错误中断配置，分配01号中断 */
    if (0x1FFu == M4_INTC->SEL1_f.INTSEL)
    {
        M4_INTC->SEL1_f.INTSEL = INT_USART2_EI;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int001_IRQn);
    NVIC_SetPriority(Int001_IRQn, DDL_IRQ_PRIORITY_13);
    NVIC_EnableIRQ(Int001_IRQn);

    /*! Enable RX && TX function */
    M4_USART2->CR1_f.RE = Enable;   ///< 接收使能
    M4_USART2->CR1_f.RIE = Enable;  ///< 接收中断使能
    M4_USART2->CR1_f.TE = Enable;   ///< 发送使能



}



/**
 *******************************************************************************
 ** \brief USART RX error irq callback function.
 **
 ** \param [in] None
 **
 ** \retval None
 **
 ******************************************************************************/
void IRQ001_Handler(void)
{
    if (ROUTE_USART->SR & (1u << 1))  ///< 帧错误
    {
        ROUTE_USART->CR1_f.CFE = 1ul;
    }
    if (ROUTE_USART->SR & (1u << 0))  ///< 校验错误
    {
        ROUTE_USART->CR1_f.CPE = 1ul;
    }
    if (ROUTE_USART->SR & (1u << 3))  ///< 接收上溢错误
    {
        ROUTE_USART->CR1_f.CORE = 1ul;
    }
}

/*!
  * @brief 设置波特率
  * @param USARTx 串口实例
  * @param u32Baudrate 波特率
  * @retval None
  */
static en_result_t SetUartBaudrate(M4_USART_TypeDef *USARTx,
                                   uint32_t u32Baudrate)
{
    uint32_t B = 0ul;
    uint32_t C = 0ul;
    uint32_t OVER8 = 0ul;
    float32_t DIV = 0.0f;
    uint64_t u64Tmp = 0u;
    uint32_t DIV_Integer = 0ul;
    uint32_t DIV_Fraction = 0xFFFFFFFFul;
    en_result_t enRet = ErrorInvalidParameter;

    C = (SystemCoreClock / (1ul << M4_SYSREG->CMU_SCFGR_f.PCLK1S)) / (1ul << (2ul * USARTx->PR_f.PSC));

    if (C > 0ul)
    {
        B = u32Baudrate;
        OVER8 = USARTx->CR1_f.OVER8;
        /* FBME = 0 Calculation formula */
        /* B = C / (8 * (2 - OVER8) * (DIV_Integer + 1)) */
        /* DIV_Integer = (C / (B * 8 * (2 - OVER8))) - 1 */
        DIV = ((float)C / ((float)B * 8.0f * (2.0f - (float)OVER8))) - 1.0f;
        DIV_Integer = (uint32_t)(DIV);

        if (!((DIV < 0.0f) || (DIV_Integer > 0xFFul)))
        {
            enRet = Ok;
            if ((DIV - (float32_t)DIV_Integer) > 0.00001f)
            {
                /* FBME = 1 Calculation formula */
                /* B = C * (128 + DIV_Fraction) / (8 * (2 - OVER8) * (DIV_Integer + 1) * 256) */
                /* DIV_Fraction = ((8 * (2 - OVER8) * (DIV_Integer + 1) * 256 * B) / C) - 128 */
                /* E = (C * (128 + DIV_Fraction) / (8 * (2 - OVER8) * (DIV_Integer + 1) * 256 * B)) - 1 */
                /* DIV_Fraction = (((2 - OVER8) * (DIV_Integer + 1) * 2048 * B) / C) - 128 */
                u64Tmp = (uint64_t)(((uint64_t)2ul - (uint64_t)OVER8) * ((uint64_t)DIV_Integer + 1ul) * (uint64_t)B);
                DIV_Fraction = (uint32_t)(2048ul * u64Tmp / C - 128ul);
                if (DIV_Fraction > 0x7Ful)
                {
                    enRet = ErrorInvalidParameter;
                }
            }

            if (Ok == enRet)
            {
                USARTx->CR1_f.FBME = (DIV_Fraction > 0x7Ful) ? 0ul : 1ul;
                USARTx->BRR_f.DIV_FRACTION = DIV_Fraction;
                USARTx->BRR_f.DIV_INTEGER = DIV_Integer;
            }
        }
    }

    return enRet;
}
/************************ (C) COPYRIGHT JYW *********END OF FILE****/
