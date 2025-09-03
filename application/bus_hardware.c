


#include <stdio.h>
#include "Bus.h"
#include "System.h"
#include "RTOS.h"

#include "bsp.h"
#include "bsp_time.h"
#include "bus_hardware.h"
extern struct BusStr   Bus[LOOP_MAX];// __attribute__((section(".arm.__at_0x20000000")));
// ********************************************************************
// *  函数名：      MatchEnable
// *  创建日期：    2014年11月17日
// *  函数功能：    比较匹配始能
// *  修改日期：    2014年11月17日
// *  输入参数：    unit8,on/off
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusMatchEnable(uint8 status, uint8 channel)
{
    if (0 == channel)
    {
        M4_TMRA1->ICONR_f.ITEN5 = status;
    }
    if (1 == channel)
    {
        M4_TMRA2->ICONR_f.ITEN5 = status;
    }
    if (2 == channel)
    {
        M4_TMRA3->ICONR_f.ITEN5 = status;
    }
    if (3 == channel)
    {
        M4_TMRA4->ICONR_f.ITEN5 = status;
    }

}
//void MBusMatchEnable(uint8 status, uint8 channel)
//{
//    if (0 == channel)
//    {
//        Timer6_ConfigIrq(M4_TMR61, Timer6INTENA, status);
//    }
//    if (1 == channel)
//    {
//        Timer6_ConfigIrq(M4_TMR61, Timer6INTENB, status);
//    }
//    if (2 == channel)
//    {
//        Timer6_ConfigIrq(M4_TMR61, Timer6INTENC, status);
//    }
//    if (3 == channel)
//    {
//        Timer6_ConfigIrq(M4_TMR61, Timer6INTEND, status);
//    }
//    if (4 == channel)
//    {
//        Timer6_ConfigIrq(M4_TMR62, Timer6INTENA, status);
//    }
//}



void MBusSetMatchValue(uint32 value, uint8 channel)
{
    if (0 == channel)
    {
        M4_TMRA1->CMPAR5_f.CMP = value & 0xFFFFu;
    }
    else if(1 == channel)
    {
        M4_TMRA2->CMPAR5_f.CMP = value & 0xFFFFu;
    }
    else if(2 == channel)
    {
        M4_TMRA3->CMPAR5_f.CMP = value & 0xFFFFu;
    }
    else if(3 == channel)
    {
        M4_TMRA4->CMPAR5_f.CMP = value & 0xFFFFu;
    }


}
//void MBusSetMatchValue(uint32 value, uint8 channel)
//{
//    if (0 == channel)
//    {
//        M4_TMR61->GCMAR = value & 0xFFFFu;
//    }
//    else if(1 == channel)
//    {
//        M4_TMR61->GCMBR = value & 0xFFFFu;
//    }
//    else if(2 == channel)
//    {
//        M4_TMR61->GCMCR = value & 0xFFFFu;
//    }
//    else if(3 == channel)
//    {
//        M4_TMR61->GCMDR = value & 0xFFFFu;
//    }
//    else if(4 == channel)
//    {
//        M4_TMR62->GCMAR = value & 0xFFFFu;
//    }

//}

extern uint8_t  m_CurrentCount;



void IRQ015_Handler(void)
{
//    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
//	  LED_ON();
    if(Bus[CHANNEL1].SendCount == Bus[CHANNEL1].SendLength)
    {   CH1_LOW_OUT();
        M4_TMRA1->CMPAR5_f.CMP = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount] + MBUS_DELAY_WIDTH) ;
        Bus[CHANNEL1].SendCount++;
        LineStatus.HighCount[CHANNEL1] = 0xffffffff ;
			  SetSampleMode(1);

    }
    else if(Bus[CHANNEL1].SendCount >= Bus[CHANNEL1].SendLength)
    {

        M4_TMRA1->ICONR_f.ITEN5 = Disable;
        CH1_DISABLE();// 转入输入状态
        OS_EVENT_Set(&Bus[CHANNEL1].EventSendOk);

        Bus[CHANNEL1].BeginReceive = 1;
        Bus[CHANNEL1].BeginAdCount = m_CurrentCount;
    }
    else
    {
        if(Bus[CHANNEL1].SendCount % 2)
        {
            CH1_HIGH_OUT();
            //清零，当为大于1的时候，可以进行采集，防止采样到低电平
            LineStatus.HighCount[CHANNEL1] = 0 ;
        }
        else
        {
            //结束采集
            LineStatus.HighCount[CHANNEL1] = 0xffffffff ;
            CH1_LOW_OUT();
        }
        //配置新的参数
        M4_TMRA1->CMPAR5_f.CMP = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount]) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount]);// & 0xFFFFu;

        Bus[CHANNEL1].SendCount++;
    }
//	  LED_OFF();

}

void IRQ016_Handler(void)
{
//    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
//	  LED_ON();
    if(Bus[CHANNEL2].SendCount == Bus[CHANNEL2].SendLength)
    {   CH2_LOW_OUT();
        M4_TMRA2->CMPAR5_f.CMP = (Bus[CHANNEL2].SendBuff[Bus[CHANNEL2].SendCount] + MBUS_DELAY_WIDTH) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount] + MBUS_DELAY_WIDTH) ;
        Bus[CHANNEL2].SendCount++;
        LineStatus.HighCount[CHANNEL2] = 0xffffffff ;
			  SetSampleMode(1);

    }
    else if(Bus[CHANNEL2].SendCount >= Bus[CHANNEL2].SendLength)
    {

        M4_TMRA2->ICONR_f.ITEN5 = Disable;
        CH2_DISABLE();// 转入输入状态
        OS_EVENT_Set(&Bus[CHANNEL2].EventSendOk);

        Bus[CHANNEL2].BeginReceive = 1;
        Bus[CHANNEL2].BeginAdCount = m_CurrentCount;
    }
    else
    {
        if(Bus[CHANNEL2].SendCount % 2)
        {
            CH2_HIGH_OUT();
            //清零，当为大于1的时候，可以进行采集，防止采样到低电平
            LineStatus.HighCount[CHANNEL2] = 0 ;
        }
        else
        {
            //结束采集
            LineStatus.HighCount[CHANNEL2] = 0xffffffff ;
            CH2_LOW_OUT();
        }
        //配置新的参数
        M4_TMRA2->CMPAR5_f.CMP = (Bus[CHANNEL2].SendBuff[Bus[CHANNEL2].SendCount]) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount]);// & 0xFFFFu;

        Bus[CHANNEL2].SendCount++;
    }
//		LED_OFF();
}

void IRQ017_Handler(void)
{
//    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
//	LED_ON();
    if(Bus[CHANNEL3].SendCount == Bus[CHANNEL3].SendLength)
    {   CH3_LOW_OUT();
        M4_TMRA3->CMPAR5_f.CMP = (Bus[CHANNEL3].SendBuff[Bus[CHANNEL3].SendCount] + MBUS_DELAY_WIDTH) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount] + MBUS_DELAY_WIDTH) ;
        Bus[CHANNEL3].SendCount++;
        LineStatus.HighCount[CHANNEL3] = 0xffffffff ;
			  SetSampleMode(1);

    }
    else if(Bus[CHANNEL3].SendCount >= Bus[CHANNEL3].SendLength)
    {

        M4_TMRA3->ICONR_f.ITEN5 = Disable;
        CH3_DISABLE();// 转入输入状态
        OS_EVENT_Set(&Bus[CHANNEL3].EventSendOk);

        Bus[CHANNEL3].BeginReceive = 1;
        Bus[CHANNEL3].BeginAdCount = m_CurrentCount;
    }
    else
    {
        if(Bus[CHANNEL3].SendCount % 2)
        {
            CH3_HIGH_OUT();
            //清零，当为大于1的时候，可以进行采集，防止采样到低电平
            LineStatus.HighCount[CHANNEL3] = 0 ;
        }
        else
        {
            //结束采集
            LineStatus.HighCount[CHANNEL3] = 0xffffffff ;

            CH3_LOW_OUT();
        }
        //配置新的参数
        M4_TMRA3->CMPAR5_f.CMP = (Bus[CHANNEL3].SendBuff[Bus[CHANNEL3].SendCount]) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount]);// & 0xFFFFu;

        Bus[CHANNEL3].SendCount++;
    }
//		LED_OFF();
}

void IRQ018_Handler(void)
{
//    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
//	  LED_ON();

    if(Bus[CHANNEL4].SendCount == Bus[CHANNEL4].SendLength)
    {   CH4_LOW_OUT();
        M4_TMRA4->CMPAR5_f.CMP = (Bus[CHANNEL4].SendBuff[Bus[CHANNEL4].SendCount] + MBUS_DELAY_WIDTH) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount] + MBUS_DELAY_WIDTH) ;
        Bus[CHANNEL4].SendCount++;
        LineStatus.HighCount[CHANNEL4] = 0xffffffff ;
			  SetSampleMode(1);
    }
    else if(Bus[CHANNEL4].SendCount >= Bus[CHANNEL4].SendLength)
    {

        M4_TMRA4->ICONR_f.ITEN5 = Disable;
        CH4_DISABLE();// 转入输入状态
        OS_EVENT_Set(&Bus[CHANNEL4].EventSendOk);

        Bus[CHANNEL4].BeginReceive = 1;
        Bus[CHANNEL4].BeginAdCount = m_CurrentCount;
    }
    else
    {
        if(Bus[CHANNEL4].SendCount % 2)
        {
            CH4_HIGH_OUT();
            //清零，当为大于1的时候，可以进行采集，防止采样到低电平
            LineStatus.HighCount[CHANNEL4] = 0 ;
        }
        else
        {
//            LineStatus.m_RealOutVoltage[CHANNEL3] = LineStatus.m_OutVoltage[CHANNEL3]; //下降之前采集
//            LineStatus.m_RealHighCurrent[CHANNEL3] = LineStatus.m_HighCurrent[CHANNEL3]; //下降之前采集
//            LineStatus.m_RealLowCurrent[CHANNEL3] = LineStatus.m_LowCurrent[CHANNEL3]; //下降之前采集
            //结束采集
            LineStatus.HighCount[CHANNEL4] = 0xffffffff ;

            CH4_LOW_OUT();
        }

        //配置新的参数
        M4_TMRA4->CMPAR5_f.CMP = (Bus[CHANNEL4].SendBuff[Bus[CHANNEL4].SendCount]) ;
//        M4_TMR61->GCMAR = (Bus[CHANNEL1].SendBuff[Bus[CHANNEL1].SendCount]);// & 0xFFFFu;

        Bus[CHANNEL4].SendCount++;
    }
//		LED_OFF();
}


void SetSampleMode(uint8 mode)
{
	//  快速模式
  if(mode)
  {
      if(System.IsFast == 0)
			{
		      TIMER0_Cmd(M4_TMR01, Tim0_ChannelB, Disable);
//	        TIMER0_Cmd(M4_TMR01, Tim0_ChannelA, Enable);
				  System.IsFast=1;
			}

	}
	//其他采集
  else 
	{
      if(System.IsFast == 1)
			{
		      TIMER0_Cmd(M4_TMR01, Tim0_ChannelB, Enable);
//	        TIMER0_Cmd(M4_TMR01, Tim0_ChannelA, Disable);
				  System.IsFast=0;
			}

	}		
	
}

uint16  CheckShort = 0;

//监视是否已经发送成功
//监视短路是否有
void IRQ022_Handler(void)
{
    uint8 i;
//    uint8 cnt = 0;
//    LED_ON();
    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
    if (M4_TMRA6->BCSTR_f.OVFF && M4_TMRA6->BCSTR_f.ITENOVF)
    {
        M4_TMRA6->BCSTR_f.OVFF = 0;
        for(i = 0; i < LOOP_MAX; i++)
        {
            if(Bus[i].BeginReceive)
            {

                if((uint8)(m_CurrentCount - Bus[i].BeginAdCount)   >= 28 * 2)  //25*2
                {
                    Bus[i].BeginReceive = 0;
                    OS_EVENT_Set(&Bus[i].EventReceiveOk);
									  SetSampleMode(0);

                }
            }

            if(LineStatus.HighCount[i] != 0xffffffff)
            {
                if(LineStatus.HighCount[i] != 0 )
                {
                    LineStatus.ShortRealHighCurrent[i] = LineStatus.m_HighCurrent[i];
                    LineStatus.m_RealOutVoltage[i] = LineStatus.m_OutVoltage[i];
                }
                LineStatus.HighCount[i] ++;
            }

        }
        //监视短路
				//暂时屏蔽
//        if(CheckShort++ % 5 == 0)
//            CheckShortInt();



    }
    OS_LeaveNestableInterrupt();
  //  LED_OFF();

}
// ********************************************************************
// *  函数名：      ReadTcValue
// *  创建日期：    2014年11月17日
// *  函数功能：    设置要匹配的值
// *  修改日期：    2014年11月17日
// *  输入参数：    null
// *  输出参数：    unit32 TC value
// *  返回信息：    无
// ********************************************************************

uint32 MBusReadTcValue(uint8 channel)
{
//    return M4_TMR61->CNTER_f.CNT;
    return 0;

}

// ********************************************************************
// *  函数名：      ClearMatchInterrupt
// *  创建日期：    2014年11月17日
// *  函数功能：    清除匹配中断
// *  修改日期：    2014年11月17日
// *  输入参数：    uint8 channel
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusClearMatchInterrupt(uint8 channel)
{
    if (0 == channel)
    {
        M4_TMRA1->STFLR_f.CMPF5 = 0u;
    }
    else if (1 == channel)
    {
        M4_TMRA2->STFLR_f.CMPF5 = 0u;
    }
    else  if (2 == channel)
    {
        M4_TMRA3->STFLR_f.CMPF5 = 0u;
    }
    else if (3 == channel)
    {
        M4_TMRA4->STFLR_f.CMPF5 = 0u;
    }

}

//void MBusClearMatchInterrupt(uint8 channel)
//{
//    if (0 == channel)
//    {
//        M4_TMR61->STFLR_f.CMAF = 0u;
//    }
//    else if (1 == channel)
//    {
//        M4_TMR61->STFLR_f.CMBF = 0u;
//    }
//    else  if (2 == channel)
//    {
//        M4_TMR61->STFLR_f.CMCF = 0u;
//    }
//    else if (3 == channel)
//    {
//        M4_TMR61->STFLR_f.CMDF = 0u;
//    }

//}

void CloseTimer(uint8 channel)
{
    if (0 == channel)
    {
        M4_TMRA1->ICONR_f.ITEN5 = false;
    }
    else if (1 == channel)
    {
        M4_TMRA2->ICONR_f.ITEN5 = false;
    }
    else  if (2 == channel)
    {
        M4_TMRA3->ICONR_f.ITEN5 = false;
    }
    else if (3 == channel)
    {
        M4_TMRA4->ICONR_f.ITEN5 = false;
    }

}

void OpenTimer(uint8 channel)
{
    if (0 == channel)
    {
        M4_TMRA1->ICONR_f.ITEN5 = true;
    }
    else if (1 == channel)
    {
        M4_TMRA2->ICONR_f.ITEN5 = true;
    }
    else  if (2 == channel)
    {
        M4_TMRA3->ICONR_f.ITEN5 = true;
    }
    else if (3 == channel)
    {
        M4_TMRA4->ICONR_f.ITEN5 = true;
    }

}

//void CloseTimer(uint8 channel)
//{
//    if (0 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENA = false;
//    }
//    else if (1 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENB = false;
//    }
//    else  if (2 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENC = false;
//    }
//    else if (3 == channel)
//    {
//        M4_TMR61->ICONR_f.INTEND = false;
//    }

//}

//void OpenTimer(uint8 channel)
//{
//    if (0 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENA = true;
//    }
//    else if (1 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENB = true;
//    }
//    else  if (2 == channel)
//    {
//        M4_TMR61->ICONR_f.INTENC = true;
//    }
//    else if (3 == channel)
//    {
//        M4_TMR61->ICONR_f.INTEND = true;
//    }

//}

void IRQ008_Handler(void)
{
    uint8 i;
//    uint8 cnt = 0;
//    LED_TOGGLE();
	
    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
	
    if (M4_TMRA5->BCSTR_f.OVFF && M4_TMRA5->BCSTR_f.ITENOVF)
    {
        M4_TMRA5->BCSTR_f.OVFF = 0;
        for(i = 0; i < LOOP_MAX; i++)
        {
            if(Bus[i].PreChargeStart)
            {
                if(Bus[i].PreChargeCount <	Bus[i].	PreChargePwm)
                    MBusOutput(MBUS_HIGH, i, System.bNetMode);
                else
                    MBusOutput(MBUS_LOW, i, System.bNetMode);
                if(Bus[i].PreChargeCount++ >= 100)
                    Bus[i].PreChargeCount = 0;

            }
        }

    }


    OS_LeaveNestableInterrupt();
}


