/*!
  * @file ..\Application\bus.c
  * @brief 控制器总线通信实现
  * @details 提供总线上部件通信功能实现的主要功能及API
  * @author code
  * @version v1.0
  * @date 2021-07-09
  */

#include "bsp.h"
#include "RTOS.h"
#include "mbus.h"


/*!
  * @brief  总线输出状态设置
  * @param  status: 1：使能输出，0：禁止输出
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusOutEnable(uint8_t status, uint8_t channel)
{
    if (0 == channel)
    {
        if (status == ENABLE)
        {
            BUS1_EN_ENABLE();
        }
        else if (status == DISABLE)
        {
            BUS1_EN_DISABLE();
        }
    }
    else
    {
        if (status == ENABLE)
        {
            BUS2_EN_ENABLE();
        }
        else if (status == DISABLE)
        {
            BUS2_EN_DISABLE();
        }
    }
}

/*!
  * @brief  总线输入状态设置
  * @param  status: 1：使能输入，0：禁止输入
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusInEnable(uint8_t status, uint8_t channel)
{
    /*! 输出禁止时输入自动使能，无需设置 */
    (void) channel;
    (void) status;
}

/*!
  * @brief  总线匹配状态设置(输出比较中断设置)
  * @param  status: 1：使能，0：禁止
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusMatchEnable(uint8_t status, uint8_t channel)
{
	
    if (0 == channel)
    {
        if (status == ENABLE)
        {
            M4_TMRA2->ICONR_f.ITEN1 = Enable;
        }
        else if (status == DISABLE)
        {
            M4_TMRA2->ICONR_f.ITEN1 = Disable;
        }
    }
    else
    {
        if (status == ENABLE)
        {
            M4_TMRA1->ICONR_f.ITEN5 = Enable;
        }
        else if (status == DISABLE)
        {
            M4_TMRA1->ICONR_f.ITEN5 = Disable;
        }
    }
}

/*!
  * @brief  总线信号输出(设置定时器比较模式)
  * @param  cmd: 输出模式选择
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusOutput(uint8_t cmd, uint8_t channel)
{
    if (0 == channel)
    {
        /*! 设置输出模式 */
        if (MBUS_HIGH == cmd)	///< 输出有效电平(有效电平配置为高电平)
        {
            M4_TMRA2->PCONR1_f.CMPC = TimeraCompareMatchOutputHigh;
        }
        else if (MBUS_LOW == cmd)	///< 输出无效电平
        {
            M4_TMRA2->PCONR1_f.CMPC = TimeraCompareMatchOutputLow;
        }
        else if (MBUS_TURN == cmd)	///< 翻转
        {
            M4_TMRA2->PCONR1_f.CMPC = TimeraCompareMatchOutputReverse;
        }
        else	///< 不会对输出造成任何影响
        {
            M4_TMRA2->PCONR1_f.CMPC = TimeraCompareMatchOutputKeep;
        }
    }
    else
    {
        /*! 设置输出模式 */
        if (MBUS_HIGH == cmd)	///< 输出有效电平(有效电平配置为高电平)
        {
            M4_TMRA1->PCONR5_f.CMPC = TimeraCompareMatchOutputHigh;
        }
        else if (MBUS_LOW == cmd)	///< 输出无效电平
        {
            M4_TMRA1->PCONR5_f.CMPC = TimeraCompareMatchOutputLow;
        }
        else if (MBUS_TURN == cmd)	///< 翻转
        {
            M4_TMRA1->PCONR5_f.CMPC = TimeraCompareMatchOutputReverse;
        }
        else	///< 不会对输出造成任何影响
        {
            M4_TMRA1->PCONR5_f.CMPC = TimeraCompareMatchOutputKeep;
        }
    }
}

/*!
  * @brief  总线捕捉状态设置(中断设置)
  * @param  status: 1：使能，0：禁止
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusCaptureEnable(uint8_t status, uint8_t channel)
{
    if (0 == channel)
    {
        M4_ADC1->AWDCR_f.AWDIEN = status;   ///< ADC模拟看门狗中断使能设置
    }
    else
    {
        M4_ADC2->AWDCR_f.AWDIEN = status;
    }
}

/*!
  * @brief  设置比较寄存器匹配值
  * @param  value: 匹配值
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusSetMatchValue(uint32_t value, uint8_t channel)
{
    if (0 == channel)
    {
        M4_TMRA2->CMPAR1_f.CMP = value & 0xFFFFu;
    }
    else
    {
        M4_TMRA1->CMPAR5_f.CMP = value & 0xFFFFu;
    }
}

/*!
  * @brief  读取捕获寄存器捕获值
  * @param  channel: 回路(通道)
  * @retval 捕获值
  */
uint32_t MBusReadCaptureValue(uint8_t channel)
{
    uint32_t capture = 0;
    
    (void) channel;		///< 只有一个回路，不使用channel参数
    
    return capture;     ///< 不使用定时器捕获通道，采用ADC，该函数不使用
}

/*!
  * @brief  读取定时器计数器值
  * @param  None
  * @retval 计数器值
  */
uint32_t MBusReadTcValue(uint8_t channel)
{
    uint32_t cnt = 0;
    
    if (0 == channel)
    {
        cnt = M4_TMRA2->CNTER_f.CNT;
    }
    else
    {
        cnt = M4_TMRA1->CNTER_f.CNT;
    }
    return cnt;
}

/*!
  * @brief  清除捕获中断状态
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusClearCaptureInterrupt(uint8_t channel)
{
    if (0 == channel)
    {
        M4_ADC1->AWDSR0 &= (uint16_t)(~ADC1_CH2);
    }
    else
    {
        M4_ADC2->AWDSR0 &= (uint16_t)(~ADC2_CH5);
    }
}

/*!
  * @brief  清除匹配中断状态
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusClearMatchInterrupt(uint8_t channel)
{
    if (0 == channel)
    {
        M4_TMRA2->STFLR_f.CMPF1 = 0u;
    }
    else
    {
        M4_TMRA1->STFLR_f.CMPF5 = 0u;
    }
}

/*!
  * @brief  定时器A_UNIT1中断处理函数(回路1总线数据发送)
  * @param  None
  * @retval None
  */
void IRQ015_Handler(void)
{
    uint8_t channel;
    
    OS_INT_Enter();
    if (M4_TMRA1->STFLR_f.CMPF5 && M4_TMRA1->ICONR_f.ITEN5)
    {
        /*! 通道1匹配中断 */
        channel = 1;
        MBusClearMatchInterrupt(channel);
        // user todo
//        if (Bus[channel].SendCount == Bus[channel].SendLength)
//        {
//            MBusOutput(MBUS_LOW, channel);
//            MBusSetMatchValue(Bus[channel].SendBuff[Bus[channel].SendCount] + MBUS_DELAY_WIDTH, channel);
//            Bus[channel].SendCount++;
//        }
//        else if (Bus[channel].SendCount > Bus[channel].SendLength)
//        {
//            MBusMatchEnable(DISABLE, channel);
//            MBusOutEnable(DISABLE, channel);
//            MBusOutput(MBUS_HIGH, channel);
//            Bus[channel].TcValue = MBusReadTcValue(channel);
//            MBusSetMatchValue(Bus[channel].TcValue + 2, channel);
//            MBusInEnable(ENABLE, channel);
//            MBusCaptureEnable(ENABLE, channel);
//            Bus[channel].SendOk = 1;
//            OS_EVENT_Set(&Bus[channel].EventSendOk);
//        }
//        else
//        {
//            MBusSetMatchValue(Bus[channel].SendBuff[Bus[channel].SendCount], channel);	///< 设置匹配数
//            Bus[channel].SendCount++;
//        }
    }
    OS_INT_Leave();
}

/*!
  * @brief  定时器A_UNIT2中断处理函数(回路0总线数据发送)
  * @param  None
  * @retval None
  */
void IRQ016_Handler(void)
{
    uint8_t channel;
    
    OS_INT_Enter();
    if (M4_TMRA2->STFLR_f.CMPF1 && M4_TMRA2->ICONR_f.ITEN1)
    {
        /*! 通道1匹配中断 */
        channel = 0;
        MBusClearMatchInterrupt(channel);
        // user todo
//        if (Bus[channel].SendCount == Bus[channel].SendLength)
//        {
//            MBusOutput(MBUS_LOW, channel);
//            MBusSetMatchValue(Bus[channel].SendBuff[Bus[channel].SendCount] + MBUS_DELAY_WIDTH, channel);
//            Bus[channel].SendCount++;
//        }
//        else if (Bus[channel].SendCount > Bus[channel].SendLength)
//        {
//            MBusMatchEnable(DISABLE, channel);
//            MBusOutEnable(DISABLE, channel);
//            MBusOutput(MBUS_HIGH, channel);
//            Bus[channel].TcValue = MBusReadTcValue(channel);
//            MBusSetMatchValue(Bus[channel].TcValue + 2, channel);
//            MBusInEnable(ENABLE, channel);
//            MBusCaptureEnable(ENABLE, channel);
//            Bus[channel].SendOk = 1;
//            OS_EVENT_Set(&Bus[channel].EventSendOk);
//        }
//        else
//        {
//            MBusSetMatchValue(Bus[channel].SendBuff[Bus[channel].SendCount], channel);	///< 设置匹配数
//            Bus[channel].SendCount++;
//        }
    }
    OS_INT_Leave();
}

/*!
  * @brief  使能超时计时中断(总线返回超时)
  * @param  status: 1：使能，0：禁止
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusTimeoutMatchEnable(uint8_t status, uint8_t channel)
{
    uint32_t  u32TimeOut = 0;
    
    if (status == ENABLE)
    {
        if (0 == channel)
        {
            M4_TMR02->BCONR_f.INTENA = 0x1;
            while (0x1 != M4_TMR02->BCONR_f.INTENA)
            {
                if (u32TimeOut++ > 0x5000)
                {
                    break;
                }
            }
        }
        else
        {
            M4_TMR02->BCONR_f.INTENB = 0x1;
            while (0x1 != M4_TMR02->BCONR_f.INTENB)
            {
                if (u32TimeOut++ > 0x5000)
                {
                    break;
                }
            }
        }
    }
    else if (status == DISABLE)
    {
        if (0 == channel)
        {
            M4_TMR02->BCONR_f.INTENA = 0x0;
            while (0x0 != M4_TMR02->BCONR_f.INTENA)
            {
                if(u32TimeOut++ > 0x5000)
                {
                    break;
                }
            }
        }
        else
        {
            M4_TMR02->BCONR_f.INTENB = 0x0;
            while (0x0 != M4_TMR02->BCONR_f.INTENB)
            {
                if(u32TimeOut++ > 0x5000)
                {
                    break;
                }
            }
        }
    }
}

/*!
  * @brief  设置比较寄存器匹配值(总线返回超时时间设置)
  * @param  value: 匹配值
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusTimeoutMatchValue(uint32_t value, uint8_t channel)
{
    uint16_t cnt;
    
    if (0 == channel)
    {
        /*! 通用定时器0 ChannelA */
        cnt = M4_TMR02->CNTAR_f.CNTA;
        M4_TMR02->CMPAR_f.CMPA = value + cnt;
    }
    else
    {
        /*! 通用定时器0 ChannelB */
        cnt = M4_TMR02->CNTBR_f.CNTB;
        M4_TMR02->CMPBR_f.CMPB = value + cnt;
    }
}

/*!
  * @brief  清除中断标志(总线返回超时中断标志清理)
  * @param  channel: 回路(通道)
  * @retval None
  */
void MBusTimeoutClearITFlag(uint8_t channel)
{
    uint32_t  u32TimeOut = 0;
    
    if (0 == channel)
    {
        M4_TMR02->STFLR_f.CMAF = 0;
        while (0u != M4_TMR02->STFLR_f.CMAF)
        {
            if (u32TimeOut++ > 0x5000)
            {
                break;
            }
        }
    }
    else
    {
        M4_TMR02->STFLR_f.CMBF = 0;
        while (0u != M4_TMR02->STFLR_f.CMBF)
        {
            if (u32TimeOut++ > 0x5000)
            {
                break;
            }
        }
    }
}

/*!
  * @brief  回路0通道ADC模拟看门狗中断处理函数
  * @detail 使用ADC的模拟看门狗功能，当检测转换后的ADC值超过设定的阈值触发中断，替换原有定时器的捕获通道
  * @param  None
  * @retval None
  */
void IRQ012_Handler(void)
{
    uint8_t channel;
    uint32_t u32AwdOkCh;
    uint16_t tcValue;
    uint16_t adValue;

    OS_INT_Enter();
    channel = 0;
    u32AwdOkCh = M4_ADC1->AWDSR0 | (M4_ADC1->AWDSR1 << 16);
    if ((0x1ul << 2u) & u32AwdOkCh) ///< ADC1 Channel2
    {
        M4_ADC1->AWDSR0 &= ~(0x1ul << 2);
        // user todo
        // 屏蔽部分根据实际的程序功能修改
//        if (Bus[channel].SendOk)
//        {
//            tcValue = MBusReadTcValue(channel);
//            if ((tcValue - Bus[channel].TcValue) > MBUS_BROADCAST_MIN)
//            {
                adValue = M4_ADC1->DR2;
                if (adValue <= 1550u)       ///< 更改ADC模拟看门狗的阈值保护范围，保证能够检测返回波形的上、下沿
                {
                    M4_ADC1->AWDDR0 = 1550u;
                    M4_ADC1->AWDDR1 = 4095u;
                }
                else
                {
                    M4_ADC1->AWDDR0 = 0u;
                    M4_ADC1->AWDDR1 = 1550u;
                }
//                Bus[channel].TcValue = MBusReadTcValue(channel);
//                Bus[channel].AdcCapValue = MBusReadTcValue(channel);      ///< AdcCapValue变量与之前程序的定时器CaptureValue功能一致
//                Bus[channel].CommunionRecBuff[Bus[channel].BroadcastRecCnt++] = tcValue;
//                if (Bus[channel].BroadcastRecCnt >= 2)
//                {
//                    Bus[channel].ReceiveOk = 1;
//                    OS_EVENT_Set(&Bus[channel].EventReceiveOk);
//                }
//            }
//            else
//            {
//                __NOP();    ///< 等待下一次检测
//            }
//        }
    }
    OS_INT_Leave();
}

/*!
  * @brief  回路1通道ADC模拟看门狗中断处理函数
  * @detail 使用ADC的模拟看门狗功能，当检测转换后的ADC值超过设定的阈值触发中断，替换原有定时器的捕获通道
  * @param  None
  * @retval None
  */
void IRQ014_Handler(void)
{
    uint8_t channel;
    uint32_t u32AwdOkCh;
    uint16_t tcValue;
    uint16_t adValue;

    OS_INT_Enter();
    channel = 1;
    u32AwdOkCh = M4_ADC2->AWDSR0;
    if ((0x1ul << 5) & u32AwdOkCh)  ///< ADC2 Channel5
    {
        M4_ADC2->AWDSR0 &= ~(0x1ul << 5);
        // user todo
        // 屏蔽部分根据实际的程序功能修改
//        if (Bus[channel].SendOk)
//        {
//            tcValue = MBusReadTcValue(channel);
//            if ((tcValue - Bus[channel].TcValue) > MBUS_BROADCAST_MIN)
//            {
                adValue = M4_ADC2->DR5;
                if (adValue <= 1550u)       ///< 更改ADC模拟看门狗的阈值保护范围，保证能够检测返回波形的上、下沿
                {
                    M4_ADC2->AWDDR0 = 1550u;
                    M4_ADC2->AWDDR1 = 4095u;
                }
                else
                {
                    M4_ADC2->AWDDR0 = 0u;
                    M4_ADC2->AWDDR1 = 1550u;
                }
//                Bus[channel].TcValue = MBusReadTcValue(channel);
//                Bus[channel].AdcCapValue = MBusReadTcValue(channel);      ///< AdcCapValue变量与之前程序的定时器CaptureValue功能一致
//                Bus[channel].CommunionRecBuff[Bus[channel].BroadcastRecCnt++] = tcValue;
//                if (Bus[channel].BroadcastRecCnt >= 2)
//                {
//                    Bus[channel].ReceiveOk = 1;
//                    OS_EVENT_Set(&Bus[channel].EventReceiveOk);
//                }
//            }
//            else
//            {
//                __NOP();    ///< 等待下一次检测
//            }
//        }
    }
    OS_INT_Leave();
}

/*!
  * @brief  通用定时器0 UNIT2通道A中断处理函数
  * @detail 回路0总线数据发送完成等待接收的超时时间计数器
  * @param  None
  * @retval None
  */
void IRQ018_Handler(void)
{
    uint32_t  u32TimeOut = 0;
    
    OS_INT_Enter();
    if (M4_TMR02->STFLR_f.CMAF)
    {
        MBusTimeoutClearITFlag(0);
        MBusTimeoutMatchEnable(DISABLE, 0);
        // user todo
//        OS_EVENT_Set(&Bus[0].EventReceiveOk);
    }
    OS_INT_Leave();
}
/*!
  * @brief  通用定时器0 UNIT2通道B中断处理函数
  * @detail 回路1总线数据发送完成等待接收的超时时间计数器
  * @param  None
  * @retval None
  */
void IRQ019_Handler(void)
{
    OS_INT_Enter();
    if (M4_TMR02->STFLR_f.CMBF)
    {
        MBusTimeoutClearITFlag(1);
        MBusTimeoutMatchEnable(DISABLE, 1);
        // user todo
//        OS_EVENT_Set(&Bus[1].EventReceiveOk);
    }
    OS_INT_Leave();
}

/*!
  * @brief  毫秒超等待函数
  * @param  ms 开始时间
  * @param  timeout 超时时间
  * @retval  1:超时；0:未超时
  */
uint8_t MsTimeout(uint32_t ms, uint32_t timeout)
{
    uint32_t i;
    
    i = OS_TIME_GetTicks32() - ms;
    if (i > timeout)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/*!
  * @brief  总线任务
  * @param  None
  * @retval None
  */
void MBusTask(void)
{
    //user todo
    
    while (1)
    {
        //user todo
        
        OS_TASK_Delay(10);
    }
}

/*!
  * @brief  总线任务
  * @param  None
  * @retval None
  */
void MBus1Task(void)
{
    //user todo
    
    while (1)
    {
        //user todo
        
        OS_TASK_Delay(10);
    }
}

/*******************(C)COPYRIGHT SECAIR ********END OF FILE********/
