/*!
  * @file ..\bsp\inc\bsp_time.h
  * @brief 定义并初始化使用用到的定时器
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-28
  */

#include "bsp_time.h"
#include "hc32f46x_timer6.h"
#include "bsp_gpio.h"
#include "bus.h"
#include "system.h"
extern void TimeraUnit1_IrqCallback(void);
extern void TimeraUnit2_IrqCallback(void);
extern void Timer0B_CallBack(void);


void SetTimerA(uint8  channel, uint8 on)
{
    if(channel == 0)
        M4_TMRA1->BCSTR_f.START = on;
    else if(channel == 1)
        M4_TMRA2->BCSTR_f.START = on;
    if(channel == 2)
        M4_TMRA3->BCSTR_f.START = on;
    else if(channel == 3)
        M4_TMRA4->BCSTR_f.START = on;

}
void ClearTimerA(uint8  channel)
{
    if(channel == 0)
        M4_TMRA1->CNTER = 0;
    else if(channel == 1)
        M4_TMRA2->CNTER = 0;
    if(channel == 2)
        M4_TMRA3->CNTER = 0;
    else if(channel == 3)
        M4_TMRA4->CNTER = 0;

}


//设置四个通道的时间定时器
void TimeraUnitConfig(uint8 channel,IRQn_Type IRQn)    
{
    /*! Configuration peripheral clock */
	M4_TMRA_TypeDef *TMRA;
    M4_MSTP->FCG2 &= ~(1u << (channel+2));    ///< TimerA 时钟使能
	  
//    M4_MSTP->FCG2 &= ~(1u << 2);    ///< TimerA_1功能使能
	  if(channel ==0)
			  TMRA =M4_TMRA1;
	  if(channel ==1)
			  TMRA =M4_TMRA2;
	  if(channel ==2)
			  TMRA =M4_TMRA3;
	  if(channel ==3)
			  TMRA =M4_TMRA4;
		

    /*! TimerA单元1基本参数设置 */
    TMRA->BCSTR_f.CKDIV = 7;//20210831  6u;   ///< 64分频
    TMRA->BCSTR_f.MODE = 0u;    ///< 锯齿波计数模式
    TMRA->BCSTR_f.DIR = 1u;     ///< 向上计数模式
    TMRA->BCSTR_f.SYNST = Disable;  ///< 禁止与单元1同步启动

    /*! TimerA单元1通道5输出比较模块初始参数设置 */
    TMRA->PCONR5_f.STAC = 1u;   ///< 计数开始，端口输出高电平
    TMRA->PCONR5_f.STPC = 1u;   ///< 计数停止，端口输出保持
    TMRA->PCONR5_f.CMPC = 2u;   ///< 比较值匹配，端口输出保持
    TMRA->PCONR5_f.PERC = 2u;   ///< 周期值匹配，端口输出保持
    TMRA->PCONR5_f.FORC = 0u;   ///< 强制端口状态无效
    TMRA->CMPAR5_f.CMP = 65535u;
    TMRA->CCONR5_f.CAPMDA = 0u;     ///< 输出比较功能
    TMRA->PCONR5_f.OUTEN = Enable;  ///< 输出使能

    /*! 通道5比较值匹配中断使能 */
    TMRA->ICONR_f.ITEN5 = Enable;
    /*! 中断配置，*/
		if(Int015_IRQn == IRQn)
		{
      if (0x1FFu == M4_INTC->SEL15_f.INTSEL)
      {
        M4_INTC->SEL15_f.INTSEL = INT_TMRA1_CMP;  ///< 中断向量注册绑定
      }
	  }
		if(Int016_IRQn == IRQn)
		{
      if (0x1FFu == M4_INTC->SEL16_f.INTSEL)
      {
        M4_INTC->SEL16_f.INTSEL = INT_TMRA2_CMP;  ///< 中断向量注册绑定
      }
	  }
		if(Int017_IRQn == IRQn)
		{
      if (0x1FFu == M4_INTC->SEL17_f.INTSEL)
      {
        M4_INTC->SEL17_f.INTSEL = INT_TMRA3_CMP;  ///< 中断向量注册绑定
      }
	  }
		if(Int018_IRQn == IRQn)
		{
      if (0x1FFu == M4_INTC->SEL18_f.INTSEL)
      {
        M4_INTC->SEL18_f.INTSEL = INT_TMRA4_CMP;  ///< 中断向量注册绑定
      }
	  }
		
    NVIC_ClearPendingIRQ(IRQn);
    NVIC_SetPriority(IRQn, DDL_IRQ_PRIORITY_11);
    NVIC_EnableIRQ(IRQn);
    /*! 启动定时器 */
//    M4_TMRA1->BCSTR_f.START = Enable;
}





//10微秒，用于缓启动，
void TimeraUnit5Config(void)  
{
    /*! Configuration peripheral clock */
    M4_MSTP->FCG2 &= ~(1u << 6);    ///< TimerA_3功能使能
    /*! TimerA单元2基本参数设置 */
    M4_TMRA5->BCSTR_f.CKDIV = 6u;   ///< 64分频
    M4_TMRA5->BCSTR_f.MODE = 0u;    ///< 锯齿波计数模式
    M4_TMRA5->BCSTR_f.DIR = 1u;     ///< 向上计数模式
    M4_TMRA5->BCSTR_f.SYNST = Disable;  ///< 禁止与单元1同步启动

    /*! 设定周期计数基准值 */
    M4_TMRA5->PERAR_f.PER = (20-1)*100/128;     ///< 20us计数周期
    /*! 通道计数上溢中断使能 */
    M4_TMRA5->BCSTR_f.ITENOVF = Enable;
    /*! 中断配置，分配008号中断 */
    if (0x1FFu == M4_INTC->SEL8_f.INTSEL)
    {
        M4_INTC->SEL8_f.INTSEL = INT_TMRA5_OVF;  ///< 中断向量注册绑定
    }

    NVIC_ClearPendingIRQ(Int008_IRQn);
//最低的优先级
    NVIC_SetPriority(Int008_IRQn, DDL_IRQ_PRIORITY_13);

    NVIC_EnableIRQ(Int008_IRQn);
    /*! 启动定时器 */
//    M4_TMRA5->BCSTR_f.START = Enable;
}



//20微秒，低优先级，低于AD采样，以及编码，用于监视各种状态
void TimeraUnit6Config(void)  
{

    /*! Configuration peripheral clock */

    M4_MSTP->FCG2 &= ~(1u << 7);    ///< TimerA_6功能使能
    /*! TimerA单元基本参数设置 */
    M4_TMRA6->BCSTR_f.CKDIV = 6u;   ///< 1024分频,0.4M,2.56微秒
    M4_TMRA6->BCSTR_f.MODE = 0u;    ///< 锯齿波计数模式
    M4_TMRA6->BCSTR_f.DIR = 1u;     ///< 向上计数模式
    M4_TMRA6->BCSTR_f.SYNST = Disable;  ///< 禁止与单元1同步启动
    /*! 设定周期计数基准值 */
    M4_TMRA6->PERAR_f.PER = 8*4-1;     ///< 20us计数周期
    /*! 通道计数上溢中断使能 */
    M4_TMRA6->BCSTR_f.ITENOVF = Enable;

    /*! 中断配置，分配022号中断 */
    if (0x1FFu == M4_INTC->SEL22_f.INTSEL)

    {
        M4_INTC->SEL22_f.INTSEL = INT_TMRA6_OVF;  ///< 中断向量注册绑定
    }

    NVIC_ClearPendingIRQ(Int022_IRQn);
//最低的优先级
    NVIC_SetPriority(Int022_IRQn, DDL_IRQ_PRIORITY_14);
    NVIC_EnableIRQ(Int022_IRQn);
    /*! 启动定时器 */
    M4_TMRA6->BCSTR_f.START = Enable;
		
    
}






/*!
  * @brief 定时器周期触发ADC采样，定时器匹配中断作为触发源
  * @param None
  * @retval None
  */
//void IRQ017_Handler(void)
//{
//    uint16_t cntb = 0;
//    
//    M4_TMR01->STFLR_f.CMBF = 0;
//    cntb = M4_TMR01->CNTBR & 0xFFFFu;
//    M4_TMR01->CMPBR = cntb + 10;
//}

//配置总线的定时器，2个定时器，分别4个通道
void CompareConfigTimer6(void)
{
    uint16_t                         u16Period;
    uint16_t                         u16Compare;
    stc_timer6_basecnt_cfg_t         stcTIM6BaseCntCfg;
    stc_timer6_port_output_cfg_t     stcTIM6PWMxCfg;
    stc_timer6_gcmp_buf_cfg_t        stcGCMPBufCfg;
    stc_port_init_t                  stcPortInit;
    stc_irq_regi_conf_t              stcIrqRegiConf;

    MEM_ZERO_STRUCT(stcTIM6BaseCntCfg);
    MEM_ZERO_STRUCT(stcTIM6PWMxCfg);
    MEM_ZERO_STRUCT(stcGCMPBufCfg);
    MEM_ZERO_STRUCT(stcPortInit);
    MEM_ZERO_STRUCT(stcIrqRegiConf);



    PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM61, Enable);
//    PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM62, Enable);


    stcTIM6BaseCntCfg.enCntMode   = Timer6CntSawtoothMode;              //Sawtooth wave mode
    stcTIM6BaseCntCfg.enCntDir    = Timer6CntDirUp;                     //Counter counting up
    stcTIM6BaseCntCfg.enCntClkDiv = Timer6PclkDiv256;                     //Count clock: pclk0 //大约1.28微秒
    Timer6_Init(M4_TMR61, &stcTIM6BaseCntCfg);                          //timer6 PWM frequency, count mode and clk config
//    Timer6_Init(M4_TMR62, &stcTIM6BaseCntCfg);                          //timer6 PWM frequency, count mode and clk config
		
    u16Compare=10000;
    //1通道6路，2通道2路
    u16Period = 65535u;
    Timer6_SetPeriod(M4_TMR61, Timer6PeriodA, u16Period);               //period set
    Timer6_SetGeneralCmpValue(M4_TMR61, Timer6GenCompareA, u16Compare);    //Set General Compare RegisterA Value
    Timer6_SetGeneralCmpValue(M4_TMR61, Timer6GenCompareB, u16Compare);    //Set General Compare RegisterA Value
    Timer6_SetGeneralCmpValue(M4_TMR61, Timer6GenCompareC, u16Compare);    //Set General Compare RegisterA Value
    Timer6_SetGeneralCmpValue(M4_TMR61, Timer6GenCompareD, u16Compare);    //Set General Compare RegisterA Value

//    Timer6_SetPeriod(M4_TMR62, Timer6PeriodA, u16Period);               //period set
//		
//    u16Compare = 63530u;
//    Timer6_SetGeneralCmpValue(M4_TMR62, Timer6GenCompareA, u16Compare);    //Set General Compare RegisterA Value
//    u16Compare = 62530u;
//    Timer6_SetGeneralCmpValue(M4_TMR62, Timer6GenCompareB, u16Compare);    //Set General Compare RegisterA Value
//    u16Compare = 61530u;
//		
//    Timer6_SetGeneralCmpValue(M4_TMR62, Timer6GenCompareC, u16Compare);    //Set General Compare RegisterA Value
//    Timer6_SetGeneralCmpValue(M4_TMR62, Timer6GenCompareD, u16Compare);    //Set General Compare RegisterA Value


    /*config interrupt*/
    /* Enable timer61 GOVF interrupt */
    Timer6_ConfigIrq(M4_TMR61, Timer6INTENA, false);
    Timer6_ConfigIrq(M4_TMR61, Timer6INTENB, false);
    Timer6_ConfigIrq(M4_TMR61, Timer6INTENC, false);
    Timer6_ConfigIrq(M4_TMR61, Timer6INTEND, false);
//    Timer6_ConfigIrq(M4_TMR62, Timer6INTENA, false);
//    Timer6_ConfigIrq(M4_TMR62, Timer6INTENB, false);
//    Timer6_ConfigIrq(M4_TMR62, Timer6INTENC, false);
//    Timer6_ConfigIrq(M4_TMR62, Timer6INTEND, false);
//    

    stcIrqRegiConf.enIRQn = Int011_IRQn;                    //
    stcIrqRegiConf.enIntSrc = INT_TMR61_GCMA;               //Select Event interrupt of timer61
 //   stcIrqRegiConf.pfnCallback = &CompareOutCallBackChannel_1;  //Callback function
    enIrqRegistration(&stcIrqRegiConf);                     //Registration IRQ
    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);            //Clear Pending
    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_08);//Set priority
    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);                   //Enable NVIC

    stcIrqRegiConf.enIRQn = Int012_IRQn;                    //
    stcIrqRegiConf.enIntSrc = INT_TMR61_GCMB;               //Select Event interrupt of timer61
//    stcIrqRegiConf.pfnCallback = &CompareOutCallBackChannel_2;  //Callback function
    enIrqRegistration(&stcIrqRegiConf);                     //Registration IRQ
    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);            //Clear Pending
    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_08);//Set priority
    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);                   //Enable NVIC

    stcIrqRegiConf.enIRQn = Int013_IRQn;                    //
    stcIrqRegiConf.enIntSrc = INT_TMR61_GCMC;               //Select Event interrupt of timer61
//    stcIrqRegiConf.pfnCallback = &CompareOutCallBackChannel_3;  //Callback function
    enIrqRegistration(&stcIrqRegiConf);                     //Registration IRQ
    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);            //Clear Pending
    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_08);//Set priority
    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);                   //Enable NVIC

    stcIrqRegiConf.enIRQn = Int014_IRQn;                    //
    stcIrqRegiConf.enIntSrc = INT_TMR61_GCMD;               //Select Event interrupt of timer61
//    stcIrqRegiConf.pfnCallback = &CompareOutCallBackChannel_4;  //Callback function
    enIrqRegistration(&stcIrqRegiConf);                     //Registration IRQ
    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);            //Clear Pending
    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_08);//Set priority
    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);                   //Enable NVIC
		



    /*start timer6*/
    Timer6_StartCount(M4_TMR61);
		int i;
//		for(i=0;i<100;i++);
//    Timer6_StartCount(M4_TMR62);
		for(i=0;i<LOOP_MAX;i++)
		   CloseTimer(i);

}
#define TMR_INI_GCMA        (INT_TMR01_GCMA)
#define TMR_INI_GCMB        (INT_TMR01_GCMB)
#define ENABLE_TMR01()      (PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM01, Enable))
#define ENABLE_TMR02()      (PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM02, Enable))


void Timer02Config(void)
{
    /*! Timer0 peripheral enable */
//    M4_MSTP->FCG2 &= ~(1u << 0);    ///< Timer0_1功能使能

    stc_tim0_base_init_t stcTimerCfg;

    ENABLE_TMR02();
    stcTimerCfg.Tim0_CounterMode = Tim0_Sync;
    stcTimerCfg.Tim0_SyncClockSource = Tim0_Pclk1;
    stcTimerCfg.Tim0_ClockDivision = Tim0_ClkDiv64;  //4微秒
    stcTimerCfg.Tim0_CmpValue = (uint16_t)(125*25/2 - 1ul);  //1毫秒进行一次中断
    TIMER0_BaseInit(M4_TMR02, Tim0_ChannelB, &stcTimerCfg);

    /* Enable channel A interrupt */



    M4_TMR02->BCONR_f.INTENB = Enable;
    /*! 中断配置，分配019号中断 */
    if (0x1FFu == M4_INTC->SEL19_f.INTSEL)
    {
        M4_INTC->SEL19_f.INTSEL = INT_TMR02_GCMB;  ///< 中断向量注册绑定
    }
    /*! NVIC设置 */
    NVIC_ClearPendingIRQ(Int019_IRQn);
    NVIC_SetPriority(Int019_IRQn, DDL_IRQ_PRIORITY_15);
    NVIC_EnableIRQ(Int019_IRQn);

    TIMER0_Cmd(M4_TMR02, Tim0_ChannelB, Enable);


}





/************************ (C) COPYRIGHT JYW *********END OF FILE****/
