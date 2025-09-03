/*!
  * @file ..\bsp\bsp_adc.c
  * @brief 初始化adc模块，配置ADC通道
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-31
  */

#include "bsp_adc.h"
#include "bsp.h"
#include "hc32_ddl.h"
#include "bus.h"
#include "stdlib.h"
#include "hc32f46x_dmac.h"
/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
/*
 * If you remap the mapping between the channel and the pin with the function
 * ADC_ChannleRemap, define ADC_CH_REMAP as non-zero, otherwise define as 0.
 */
#define ADC_CH_REMAP                (0u)

/* ADC clock selection definition. */
#define ADC_CLK_PCLK                (1u)
#define ADC_CLK_MPLLQ               (2u)
#define ADC_CLK_UPLLR               (3u)


#define  SA_SAMPLE_TIME        250
#define  SB_SAMPLE_TIME        40


/* Select MPLLQ as ADC clock. */
#define ADC_CLK                     (ADC_CLK_PCLK)

/* ADC1 channel definition for this example. */

//ADC1返回电流的通道转换关系
#define   ADC1_CURRENT0    11   //
#define   ADC1_CURRENT1    2   //
#define   ADC1_CURRENT2    14  //
#define   ADC1_CURRENT3    0  //

#define   ADC1_CURRENT4    12 //
#define   ADC1_CURRENT5    13 //
#define   ADC1_CURRENT6    15 //
#define   ADC1_CURRENT7    3  //
#define   ADC1_CURRENT8    1  //


/*
ADC1:
AD_DZ1  1回路探头返回电流  ADC12_IN11
AD_DZ2  2回路探头返回电流  ADC1_IN2

I_IN1   1回路高端电流      ADC1_IN12   0
AD_DZ5  1回路低端电流      ADC1_IN13   1
AD_DZ8  4回路低端电流      ADC1_IN15		6
I_IN2   2回路高端电流      ADC1_IN3			2
AD_DZ6  2回路低端电流      ADC1_IN1			4
I_IN8   4回路电压          ADC1_IN14		5
I_IN6   2回路电压          ADC1_IN0			3


ADC2:
AD_DZ3  3回路探头返回电流  ADC12_IN5
AD_DZ4  4回路探头返回电流  ADC12_IN8
I_IN4   4回路高端电流      ADC12_IN9		11
I_IN3   3回路高端电流      ADC12_IN6		7
AD_DZ7  3回路低端电流      ADC12_IN7		9
I_IN5   1回路电压          ADC12_IN10		10
I_IN7   3回路电压          ADC12_IN4		8


*/

#define ADC1_SA_NORMAL_CHANNEL      (ADC1_CH4 | ADC1_CH5 | ADC1_CH6  | ADC1_CH7 | ADC1_CH8)
#define ADC1_SA_CHANNEL             (ADC1_SA_NORMAL_CHANNEL)
#define ADC1_SA_CHANNEL_COUNT       (5u)

#define ADC1_SB_NORMAL_CHANNEL      (ADC1_CH0 | ADC1_CH1 | ADC1_CH2 | ADC1_CH3 )      //对应电路板 探头返回 3，4，2，7
#define ADC1_SB_CHANNEL             (ADC1_SB_NORMAL_CHANNEL)
#define ADC1_SB_CHANNEL_COUNT       (4u)


#define ADC1_CHANNEL                (ADC1_SA_CHANNEL | ADC1_SB_CHANNEL)

/* ADC1 channel sampling time.      ADC1_CH0  ADC1_CH10 */
//B序列快，A可以慢
#define ADC1_SA_CHANNEL_SAMPLE_TIME { SA_SAMPLE_TIME,     SA_SAMPLE_TIME ,SA_SAMPLE_TIME,     SA_SAMPLE_TIME, SA_SAMPLE_TIME }

/* ADC1 channel sampling time.      ADC1_CH4   ADC1_CH5   ADC1_CH6 */
#define ADC1_SB_CHANNEL_SAMPLE_TIME { SB_SAMPLE_TIME,     SB_SAMPLE_TIME, SB_SAMPLE_TIME,     SB_SAMPLE_TIME }

/* ADC2 channel definition for this example. */
//ADC2返回电流的通道转换关系,要再ADC_INx的基础上减去4
#define   ADC2_CURRENT0    1   //   
#define   ADC2_CURRENT1    4   //
#define   ADC2_CURRENT2    6  //    
#define   ADC2_CURRENT3    0 //

#define   ADC2_CURRENT4    5  //
#define   ADC2_CURRENT5    2  // 
#define   ADC2_CURRENT6    3  //    


//#define   ADC2_CURRENT0    4   //
//#define   ADC2_CURRENT1    5   //
//#define   ADC2_CURRENT2    6  //
//#define   ADC2_CURRENT3    7  //
//#define   ADC2_CURRENT4    8  //
//#define   ADC2_CURRENT5    9  //
//#define   ADC2_CURRENT6    10 //




//#define ADC2_SA_NORMAL_CHANNEL      (ADC2_CH5 | ADC2_CH7 |ADC2_CH9 | ADC2_CH11)    //对应于电流检测 5，6，8，1
#define ADC2_SA_NORMAL_CHANNEL      ((ADC2_CH4) | (ADC2_CH5) | ADC2_CH6 )    //对应于电流检测 5，6，8，1 ,必须要转换到  ad通道0-7 ,减少4，

//#define ADC2_SA_AVG_CHANNEL         (ADC2_CH5)
#define ADC2_SA_CHANNEL             (ADC2_SA_NORMAL_CHANNEL )//| ADC2_SA_AVG_CHANNEL)
#define ADC2_SA_CHANNEL_COUNT       (3u)

//#define ADC2_SB_NORMAL_CHANNEL      (ADC2_CH4| ADC2_CH6 |ADC2_CH8 | ADC2_CH10)  //对应于探头返回 5，6，8，1
#define ADC2_SB_NORMAL_CHANNEL      (ADC2_CH0 | ADC2_CH1 | (ADC2_CH2) | (ADC2_CH3) )  //对应于探头返回 5，6，8，1
#define ADC2_SB_CHANNEL             (ADC2_SB_NORMAL_CHANNEL)
#define ADC2_SB_CHANNEL_COUNT       (4u)

#define ADC2_AVG_CHANNEL            (ADC2_SA_AVG_CHANNEL)
#define ADC2_CHANNEL                (ADC2_SA_CHANNEL | ADC2_SB_CHANNEL)

/* ADC2 channel sampling time.     ADC2_CH0  ADC2_CH5 */
#define ADC2_SA_CHANNEL_SAMPLE_TIME {SA_SAMPLE_TIME,     SA_SAMPLE_TIME ,SA_SAMPLE_TIME  }

/* ADC2 channel sampling time.     ADC2_CH2  ADC2_CH3 */
#define ADC2_SB_CHANNEL_SAMPLE_TIME { SB_SAMPLE_TIME,     SB_SAMPLE_TIME ,     SA_SAMPLE_TIME,     SA_SAMPLE_TIME}

/* ADC resolution definitions. */
#define ADC_RESOLUTION_8BIT         (8u)
#define ADC_RESOLUTION_10BIT        (10u)
#define ADC_RESOLUTION_12BIT        (12u)

#define ADC1_RESOLUTION             (ADC_RESOLUTION_12BIT)
#define ADC2_RESOLUTION             (ADC_RESOLUTION_12BIT)

/* ADC reference voltage. The voltage of pin VREFH. */
#define ADC_VREF                    (3.2879f)

/* ADC accuracy. */
#define ADC1_ACCURACY               (1ul << ADC1_RESOLUTION)

/* Timer definition for this example. */
#define TMR_UNIT                    (M4_TMR02)

/* ADC interrupt flag bit mask definition. */
#define ADC1_SA_IRQ_BIT             (1ul << 0u)
#define ADC1_SB_IRQ_BIT             (1ul << 1u)
#define ADC2_SA_IRQ_BIT             (1ul << 2u)
#define ADC2_SB_IRQ_BIT             (1ul << 3u)


static uint16_t m_au16Adc1SaValue[ADC1_CH_COUNT];
static uint16_t m_au16Adc1SbValue[ADC1_CH_COUNT];
static uint16_t m_au16Adc2SaValue[ADC2_CH_COUNT];
static uint16_t m_au16Adc2SbValue[ADC2_CH_COUNT];





static void DmaConfig(void);
static void DmaInitConfig(void);
static void DmaIrqConfig(void);
static void DmaIrqRegister(stc_irq_regi_conf_t *pstcCfg, uint32_t u32Priority);


/* DMA definition for ADC1. */
#define ADC1_SA_DMA_UNIT            (M4_DMA1)
#define ADC1_SA_DMA_CH              (DmaCh0)
#define ADC1_SA_DMA_PWC             (PWC_FCG0_PERIPH_DMA1)
#define ADC1_SA_DMA_TRGSRC          (EVT_ADC1_EOCA)
#define ADC1_SA_DMA_IRQ_NUM         (INT_DMA1_BTC0)
#define ADC1_SA_DMA_INT_CB          (Dma1Btc0_IrqHandler)

#define ADC1_SB_DMA_UNIT            (M4_DMA1)
#define ADC1_SB_DMA_CH              (DmaCh1)
#define ADC1_SB_DMA_PWC             (PWC_FCG0_PERIPH_DMA1)
#define ADC1_SB_DMA_TRGSRC          (EVT_ADC1_EOCB)
#define ADC1_SB_DMA_IRQ_NUM         (INT_DMA1_BTC1)
#define ADC1_SB_DMA_INT_CB          (Dma1Btc1_IrqHandler)

/* DMA definition for ADC2. */
#define ADC2_SA_DMA_UNIT            (M4_DMA2)
#define ADC2_SA_DMA_CH              (DmaCh2)
#define ADC2_SA_DMA_PWC             (PWC_FCG0_PERIPH_DMA2)
#define ADC2_SA_DMA_TRGSRC          (EVT_ADC2_EOCA)
#define ADC2_SA_DMA_IRQ_NUM         (INT_DMA2_BTC2)
#define ADC2_SA_DMA_INT_CB          (Dma2Btc2_IrqHandler)

#define ADC2_SB_DMA_UNIT            (M4_DMA2)
#define ADC2_SB_DMA_CH              (DmaCh3)
#define ADC2_SB_DMA_PWC             (PWC_FCG0_PERIPH_DMA2)
#define ADC2_SB_DMA_TRGSRC          (EVT_ADC2_EOCB)
#define ADC2_SB_DMA_IRQ_NUM         (INT_DMA2_BTC3)
#define ADC2_SB_DMA_INT_CB          (Dma2Btc3_IrqHandler)

/* ADC interrupt flag bit mask definition. */
#define ADC1_SA_DMA_IRQ_BIT         (1ul << 0u)
#define ADC1_SB_DMA_IRQ_BIT         (1ul << 1u)
#define ADC2_SA_DMA_IRQ_BIT         (1ul << 2u)
#define ADC2_SB_DMA_IRQ_BIT         (1ul << 3u)

//static uint32_t m_u32AdcDmaIrqFlag = 0u;


/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
void AdcConfig(void);
static void AdcClockConfig(void);
static void AdcInitConfig(void);
static void AdcChannelConfig(void);
static void AdcTriggerConfig(void);
//static void AdcIrqConfig(void);
//static void AdcIrqRegister(stc_irq_regi_conf_t *pstcCfg, uint32_t u32Priority);

static void Timer01Config(void);
//static void Timer02Config(void);

static void AdcSetChannelPinMode(const M4_ADC_TypeDef *ADCx,
                                 uint32_t u32Channel,
                                 en_pin_mode_t enMode);
static void AdcSetPinMode(uint8_t u8AdcPin, en_pin_mode_t enMode);

/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/
//static uint16_t m_au16Adc1Value[ADC1_CH_COUNT];
//static uint16_t m_au16Adc2Value[ADC2_CH_COUNT];

static uint32_t m_u32AdcIrqFlag = 0u;


uint16_t  m_ReturnValue[MAX_RE_AD][LOOP_MAX];
uint16_t  m_OutVoltage[MAX_RE_AD][LOOP_MAX];



//uint16_t  m_HighCurrent[LOOP_MAX];
//uint16_t  m_LowCurrent[LOOP_MAX];
//uint16_t  m_OutVoltage[LOOP_MAX];
//uint32_t  m_RealHighCurrent[LOOP_MAX];
//uint32_t  m_RealLowCurrent[LOOP_MAX];
//uint32_t  m_RealOutVoltage[LOOP_MAX];

//uint32_t  m_AdjustHighCurrent[LOOP_MAX];
//uint32_t  m_AdjustLowCurrent[LOOP_MAX];




uint16_t  m_OverloadValue[MAX_OVERLOAD_BUFF][LOOP_MAX];
uint8     m_OverloadCount = 0;

uint16_t  m_AllValue[MAX_AllVALUE_BUFF][12];
uint8_t  m_AllValueCount = 0;

uint8_t  m_ReturnCount[LOOP_MAX];

uint8_t  m_CurrentCount;
uint8_t  m_VoltageCount;


static void AdcInitParam(void);
//static void AdcTriggerConfig(void);
//static void AdcIrqConfig(void);
//static void AdcIrqRegister(stc_irq_regi_conf_t *pstcCfg, uint32_t u32Priority);
extern void ADC1ChCmp_IrqHandler(void);
extern void ADC2ChCmp_IrqHandler(void);

/* ADC1 channel definition for this example. */


//static uint16_t Adc1Value[ADC1_CH_COUNT];


/*!
  * @brief  Initialize Adc.
  * @param  None
  * @retval None
  */
void AdcInit(void)
{
    AdcInitParam();
    AdcChannelConfig();
}

/*!
  * @brief  ADC initial configuration.
  * @param  None
  * @retval None
  */
static void AdcInitParam(void)
{
    /*! 使能ADC1、ADC2时钟 */
    M4_MSTP->FCG3 &= ~(1ul << 0);

    /*! ADC1配置 */
    M4_ADC1->STR = 0x0;  ///< 停止ADC转换
    M4_ADC1->CR0_f.ACCSEL = 0x0; ///< 12bit分辨率
    M4_ADC1->CR0_f.DFMT = 0x0;   ///< 转换数据右对齐
    M4_ADC1->CR0_f.CLREN = 0x0;  ///< 禁止自动清除
    M4_ADC1->CR0_f.MS = 0x0;    ///< 序列A单次扫描模式，序列B无效
    M4_ADC1->CR1_f.RSCHSEL = 0x1;   ///< 被序列B打断后，序列A重新开始扫描
    M4_ADC1->ICR = 0x0; ///< 禁止EOC(End Of Conversion)中断

    M4_MSTP->FCG3 &= ~(1ul << 1);
    M4_ADC2->STR = 0x0;  ///< 停止ADC转换  20230304
    M4_ADC2->CR0_f.ACCSEL = 0x0; ///< 12bit分辨率
    M4_ADC2->CR0_f.DFMT = 0x0;   ///< 转换数据右对齐
    M4_ADC2->CR0_f.CLREN = 0x0;  ///< 禁止自动清除
    M4_ADC2->CR0_f.MS = 0x0;    ///< 序列A单次扫描模式，序列B无效
    M4_ADC2->CR1_f.RSCHSEL = 0x1;   ///< 被序列B打断后，序列A重新开始扫描
    M4_ADC2->ICR = 0x0; ///< 禁止EOC(End Of Conversion)中断




}

/*!
  * @brief  ADC channel configuration.
  * @param  None
  * @retval None
  */
//static void AdcChannelConfig(void)
//{
//    uint32_t channelSel = 0;
//    uint8_t i, j;
//    __IO uint8_t *sstrReg;
//
//    uint8_t au8Adc1SaSampTime[ADC1_SA_CHANNEL_COUNT] = ADC1_SA_CHANNEL_SAMPLE_TIME;
//
//    /************* ADC1 ****************/
//    /*! ADC1序列A通道使能及采样时间设置 */
////    channelSel = ADC1_SA_CHANNEL & 0x0001FFFFul;
////    M4_ADC1->CHSELRA0 |= (uint16_t)channelSel;
////    M4_ADC1->CHSELRA1 |= (uint16_t)(channelSel >> 16);
//    /*! Set sampling time */
//    i = 0u;
//    j = 0u;
//    sstrReg = &(M4_ADC1->SSTR0);
//    while (0u != channelSel)
//    {
//        if (channelSel & 0x1ul)
//        {
//            sstrReg[i] = au8Adc1SaSampTime[j++];
//        }
//        channelSel >>= 1u;
//        i++;
//    }
//}

/*!
  * @brief  ADC channel configuration.
  * @param  None
  * @retval None
  */
uint16_t AdcGetConvertVal(uint8_t channel)
{
//    uint8_t i;
    uint16_t adcValue = 0;
    uint16_t cnt = 0;
    if (channel > 15)
    {
        channel = 15;
    }
//	if(channel == 9)
//	{
//		channel = 5;
//		__IO const uint16_t *pu16DataReg = &(M4_ADC2->DR0);
//		M4_ADC2->CHSELRA0 |= 1 << channel;
//		M4_ADC2->STR = 1u;
//		cnt = 0;
//		while (0 == M4_ADC2->ISR_f.EOCAF)   ///< 等待转换完成
//		{
//			__NOP();
//			cnt++;
//			if(cnt > 2000)
//			{
//				break;
//			}
//		}
//		adcValue = pu16DataReg[channel];
//		M4_ADC2->ISR_f.EOCAF = 0;
//		M4_ADC2->STR = 0u;
//		M4_ADC2->CHSELRA0 = 0;
//		if(cnt > 2000)
//		{
//			adcValue = 4097;
//		}
//	}
//	else
    {
        __IO const uint16_t *pu16DataReg = &(M4_ADC1->DR0);
        M4_ADC1->CHSELRA0 |= 1 << channel;
        M4_ADC1->STR = 1u;
        cnt = 0;
        while (0 == M4_ADC1->ISR_f.EOCAF)   ///< 等待转换完成
        {
            __NOP();
            cnt++;
            if(cnt > 600)
            {
                break;
            }
        }
        adcValue = pu16DataReg[channel];
        M4_ADC1->ISR_f.EOCAF = 0;
        M4_ADC1->STR = 0u;
        M4_ADC1->CHSELRA0 = 0;
        if(cnt > 600)
        {
            adcValue = 4097;
        }
    }
    return adcValue;
}
uint16_t Adc2GetConvertVal(uint8_t channel)
{
//    uint8_t i;
    uint16_t adcValue = 0;
    uint16_t cnt = 0;
    if (channel > 15)
    {
        channel = 15;
    }
    if(channel == 9)
    {
        channel = 5;
        __IO const uint16_t *pu16DataReg = &(M4_ADC2->DR0);
        M4_ADC2->CHSELRA0 |= 1 << channel;
        M4_ADC2->STR = 1u;
        cnt = 0;
        while (0 == M4_ADC2->ISR_f.EOCAF)   ///< 等待转换完成
        {
            __NOP();
            cnt++;
            if(cnt > 600)
            {
                break;
            }
        }
        adcValue = pu16DataReg[channel];
        M4_ADC2->ISR_f.EOCAF = 0;
        M4_ADC2->STR = 0u;
        M4_ADC2->CHSELRA0 = 0;
        if(cnt > 600)
        {
            adcValue = 4097;
        }
    }
    return adcValue;
}

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
/**
 *******************************************************************************
 ** \brief  ADC configuration, including clock configuration, initial configuration
 **         and channel configuration, trigger source configuration and interrupt
 **         configuration.
 **
 ** \param  None.
 **
 ** \retval None.
 **
 ******************************************************************************/
void AdcConfig(void)
{
    AdcClockConfig();
    AdcInitConfig();    //配置采样时钟，A和B之间的关系，12位，对齐
    AdcChannelConfig(); //配置通道采样时间，分别把A和B加到Ad1和AD2，然后使能4个中断
    AdcTriggerConfig();  //配置触发方式
//    AdcIrqConfig();      //配置中断
    Timer01Config();
//	  Timer02Config();
    DmaConfig();

    M4_PORT->PWPR = 0xA501u;    ///< GPIO寄存器写使能

//	    M4_PORT->PWPR = 0xA500u;    ///< GPIO寄存器写禁止
//
//	   while (1u)
//    {
//
////      LED_OFF();
//     	LED_TOGGLE();
//        /* Check ADC1 SA. */
//        if (m_u32AdcIrqFlag & ADC1_SA_IRQ_BIT)
//        {
//            m_u32AdcIrqFlag &= ~ADC1_SA_IRQ_BIT;
//            /* ADC1 channel 10 maps pin ADC12_IN10 by default. */
//            // Do something.
////			   LED_TOGGLE();
//        }
//  //    LED_OFF();
//     	LED_TOGGLE();

//        /* Check ADC1 SB. */
//        if (m_u32AdcIrqFlag & ADC1_SB_IRQ_BIT)
//        {
//            m_u32AdcIrqFlag &= ~ADC1_SB_IRQ_BIT;
//            // Do something.
//        }
////      LED_OFF();
//     	LED_TOGGLE();

//        /* Check ADC2 SA. */
//        if (m_u32AdcIrqFlag & ADC2_SA_IRQ_BIT)
//        {
//            m_u32AdcIrqFlag &= ~ADC2_SA_IRQ_BIT;
//            // Do something.
//        }
////        LED_OFF();
//   	LED_TOGGLE();

//        /* Check ADC2 SB. */
//        if (m_u32AdcIrqFlag & ADC2_SB_IRQ_BIT)
//        {
//            m_u32AdcIrqFlag &= ~ADC2_SB_IRQ_BIT;
//            // Do something.
//        }
// //       LED_OFF();
//   	LED_TOGGLE();
//    }
//
//
}

/**
 *******************************************************************************
 ** \brief  ADC clock configuration.
 **
 ** \note   1) ADCLK max frequency is 60MHz.
 **         2) If PCLK2 and PCLK4 are selected as the ADC clock,
 **            the following conditions must be met:
 **            a. ADCLK(PCLK2) max 60MHz;
 **            b. PCLK4 : ADCLK = 1:1, 2:1, 4:1, 8:1, 1:2, 1:4
 **
 ******************************************************************************/
static void AdcClockConfig(void)
{
#if (ADC_CLK == ADC_CLK_PCLK)
    stc_clk_sysclk_cfg_t stcSysclkCfg;

    /* Set bus clock division, depends on the system clock frequency. */
    stcSysclkCfg.enHclkDiv  = ClkSysclkDiv1;  // Max 168MHz
    stcSysclkCfg.enExclkDiv = ClkSysclkDiv2;  // Max 84MHz
    stcSysclkCfg.enPclk0Div = ClkSysclkDiv1;  // Max 168MHz
    stcSysclkCfg.enPclk1Div = ClkSysclkDiv2;  // Max 84MHz
    stcSysclkCfg.enPclk2Div = ClkSysclkDiv2; // Max 60MHz
//    stcSysclkCfg.enPclk2Div = ClkSysclkDiv64; // Max 60MHz

    stcSysclkCfg.enPclk3Div = ClkSysclkDiv4;  // Max 42MHz
    stcSysclkCfg.enPclk4Div = ClkSysclkDiv32; // Max 84MHz.
    CLK_SysClkConfig(&stcSysclkCfg);
    CLK_SetPeriClkSource(ClkPeriSrcPclk);

#elif (ADC_CLK == ADC_CLK_MPLLQ)
    stc_clk_xtal_cfg_t stcXtalCfg;
    stc_clk_mpll_cfg_t stcMpllCfg;

    if (CLKSysSrcMPLL == CLK_GetSysClkSource())
    {
        /*
         * Configure MPLLQ(same as MPLLP and MPLLR) when you
         * configure MPLL as the system clock.
         */
    }
    else
    {
        /* Use XTAL as MPLL source. */
        stcXtalCfg.enFastStartup = Enable;
        stcXtalCfg.enMode = ClkXtalModeOsc;
        stcXtalCfg.enDrv  = ClkXtalLowDrv;
        CLK_XtalConfig(&stcXtalCfg);
        CLK_XtalCmd(Enable);

        /* Set MPLL out 240MHz. */
        stcMpllCfg.pllmDiv = 1u;
        /* mpll = 8M / pllmDiv * plln */
        stcMpllCfg.plln    = 30u;
        stcMpllCfg.PllpDiv = 16u;
        stcMpllCfg.PllqDiv = 16u;
        stcMpllCfg.PllrDiv = 16u;
        CLK_SetPllSource(ClkPllSrcXTAL);
        CLK_MpllConfig(&stcMpllCfg);
        CLK_MpllCmd(Enable);
    }
    CLK_SetPeriClkSource(ClkPeriSrcMpllp);

#elif (ADC_CLK == ADC_CLK_UPLLR)
    stc_clk_xtal_cfg_t stcXtalCfg;
    stc_clk_upll_cfg_t stcUpllCfg;

    MEM_ZERO_STRUCT(stcXtalCfg);
    MEM_ZERO_STRUCT(stcUpllCfg);

    /* Use XTAL as UPLL source. */
    stcXtalCfg.enFastStartup = Enable;
    stcXtalCfg.enMode = ClkXtalModeOsc;
    stcXtalCfg.enDrv  = ClkXtalLowDrv;
    CLK_XtalConfig(&stcXtalCfg);
    CLK_XtalCmd(Enable);

    /* Set UPLL out 240MHz. */
    stcUpllCfg.pllmDiv = 2u;
    /* upll = 8M(XTAL) / pllmDiv * plln */
    stcUpllCfg.plln    = 60u;
    stcUpllCfg.PllpDiv = 16u;
    stcUpllCfg.PllqDiv = 16u;
    stcUpllCfg.PllrDiv = 16u;
    CLK_SetPllSource(ClkPllSrcXTAL);
    CLK_UpllConfig(&stcUpllCfg);
    CLK_UpllCmd(Enable);
    CLK_SetPeriClkSource(ClkPeriSrcUpllr);
#endif
}

/**
 *******************************************************************************
 ** \brief  ADC initial configuration.
 **
 ******************************************************************************/
static void AdcInitConfig(void)
{
    stc_adc_init_t stcAdcInit;

    MEM_ZERO_STRUCT(stcAdcInit);

//默认12位

#if (ADC1_RESOLUTION == ADC_RESOLUTION_8BIT)
    stcAdcInit.enResolution = AdcResolution_8Bit;
#elif (ADC1_RESOLUTION == ADC_RESOLUTION_10BIT)
    stcAdcInit.enResolution = AdcResolution_10Bit;
#else
    stcAdcInit.enResolution = AdcResolution_12Bit;
#endif
    //
    stcAdcInit.enDataAlign  = AdcDataAlign_Right;
    stcAdcInit.enAutoClear  = AdcClren_Disable;     //自动清除功能关闭A/D 转换数据寄存器 ADC_DR 被 CPU 或者 DMA 读取后将自动被清除为“0x0000”。
    stcAdcInit.enScanMode   = AdcMode_SAOnceSBOnce;  //A,B各一次
    stcAdcInit.enRschsel    = AdcRschsel_Continue;   //A被中断后，可以继续采样
    /* 1. Enable ADC1. */
    PWC_Fcg3PeriphClockCmd(PWC_FCG3_PERIPH_ADC1, Enable);    //使能外设时钟
    /* 2. Initialize ADC1. */
    ADC_Init(M4_ADC1, &stcAdcInit);

#if (ADC2_RESOLUTION == ADC_RESOLUTION_8BIT)
    stcAdcInit.enResolution = AdcResolution_8Bit;
#elif (ADC2_RESOLUTION == ADC_RESOLUTION_10BIT)
    stcAdcInit.enResolution = AdcResolution_10Bit;
#else
    stcAdcInit.enResolution = AdcResolution_12Bit;
#endif
    /* 1. Enable ADC2. */
    PWC_Fcg3PeriphClockCmd(PWC_FCG3_PERIPH_ADC2, Enable);
    /* 2. Initialize ADC2. */
    ADC_Init(M4_ADC2, &stcAdcInit);               //参数同ADC1
}

/**
 *******************************************************************************
 ** \brief  ADC channel configuration.
 **
 ******************************************************************************/
static void AdcChannelConfig(void)
{
    stc_adc_ch_cfg_t stcChCfg;
    //分别设置每一个通道的采样时间
    uint8_t au8Adc1SaSampTime[ADC1_SA_CHANNEL_COUNT] = ADC1_SA_CHANNEL_SAMPLE_TIME;
    uint8_t au8Adc1SbSampTime[ADC1_SB_CHANNEL_COUNT] = ADC1_SB_CHANNEL_SAMPLE_TIME;
    uint8_t au8Adc2SaSampTime[ADC2_SA_CHANNEL_COUNT] = ADC2_SA_CHANNEL_SAMPLE_TIME;
    uint8_t au8Adc2SbSampTime[ADC2_SB_CHANNEL_COUNT] = ADC2_SB_CHANNEL_SAMPLE_TIME;

    //清0
    MEM_ZERO_STRUCT(stcChCfg);

    /**************************** Add ADC1 channels ****************************/
    /* 1. Set the ADC pin to analog mode. */
    AdcSetChannelPinMode(M4_ADC1, ADC1_CHANNEL, Pin_Mode_Ana);

    stcChCfg.u32Channel  = ADC1_SA_CHANNEL;
    stcChCfg.u8Sequence  = ADC_SEQ_A;
    stcChCfg.pu8SampTime = au8Adc1SaSampTime;
    /* 2. Add ADC channel. */
    ADC_AddAdcChannel(M4_ADC1, &stcChCfg);

    stcChCfg.u32Channel  = ADC1_SB_CHANNEL;
    stcChCfg.u8Sequence  = ADC_SEQ_B;
    stcChCfg.pu8SampTime = au8Adc1SbSampTime;
    /* 2. Add ADC channel. */
    ADC_AddAdcChannel(M4_ADC1, &stcChCfg);

    M4_ADC1->CHMUXR0_f.CH00MUX = ADC1_CURRENT0;
    M4_ADC1->CHMUXR0_f.CH01MUX = ADC1_CURRENT1;
    M4_ADC1->CHMUXR0_f.CH02MUX = ADC1_CURRENT2;
    M4_ADC1->CHMUXR0_f.CH03MUX = ADC1_CURRENT3;
    M4_ADC1->CHMUXR1_f.CH04MUX = ADC1_CURRENT4;
    M4_ADC1->CHMUXR1_f.CH05MUX = ADC1_CURRENT5;
    M4_ADC1->CHMUXR1_f.CH06MUX = ADC1_CURRENT6;
    M4_ADC1->CHMUXR1_f.CH07MUX = ADC1_CURRENT7;
    M4_ADC1->CHMUXR2_f.CH08MUX = ADC1_CURRENT8;

//		M4_ADC1->CHMUXR1_f.CH08MUX =ADC1_CURRENT8;




    /**************************** Add ADC2 channels ****************************/
    /* 1. Set the ADC pin to analog mode. */
    AdcSetChannelPinMode(M4_ADC2, ADC2_CHANNEL, Pin_Mode_Ana);

    stcChCfg.u32Channel  = ADC2_SA_CHANNEL;
    stcChCfg.u8Sequence  = ADC_SEQ_A;
    stcChCfg.pu8SampTime = au8Adc2SaSampTime;
    /* 2. Add ADC channel. */
    ADC_AddAdcChannel(M4_ADC2, &stcChCfg);

    stcChCfg.u32Channel  = ADC2_SB_CHANNEL;
    stcChCfg.u8Sequence  = ADC_SEQ_B;
    stcChCfg.pu8SampTime = au8Adc2SbSampTime;
    /* 2. Add ADC channel. */
    ADC_AddAdcChannel(M4_ADC2, &stcChCfg);



    M4_ADC2->CHMUXR0_f.CH00MUX = ADC2_CURRENT0;
    M4_ADC2->CHMUXR0_f.CH01MUX = ADC2_CURRENT1;
    M4_ADC2->CHMUXR0_f.CH02MUX = ADC2_CURRENT2;
    M4_ADC2->CHMUXR0_f.CH03MUX = ADC2_CURRENT3;
    M4_ADC2->CHMUXR1_f.CH04MUX = ADC2_CURRENT4;
    M4_ADC2->CHMUXR1_f.CH05MUX = ADC2_CURRENT5;
    M4_ADC2->CHMUXR1_f.CH06MUX = ADC2_CURRENT6;



//    /* 3. Configure the average channel if you need. */
//    ADC_ConfigAvg(M4_ADC2, AdcAvcnt_64);
//    /* 4. Add average channel if you need. */
//    ADC_AddAvgChannel(M4_ADC2, ADC2_AVG_CHANNEL);

    /**************************** Enable interrupts ***************************/
    /* Enable ADC1 sequence A interrupt. */
    ADC_SeqITCmd(M4_ADC1, ADC_SEQ_A, Enable);

    /* Enable ADC1 sequence B interrupt. */
    ADC_SeqITCmd(M4_ADC1, ADC_SEQ_B, Enable);

    /* Enable ADC2 sequence A interrupt. */
    ADC_SeqITCmd(M4_ADC2, ADC_SEQ_A, Enable);

    /* Enable ADC2 sequence B interrupt. */
    ADC_SeqITCmd(M4_ADC2, ADC_SEQ_B, Enable);
}

/**
 *******************************************************************************
 ** \brief  ADC trigger source configuration.
 **
 ******************************************************************************/
static void AdcTriggerConfig(void)
{
    stc_adc_trg_cfg_t stcTrgCfg;

    MEM_ZERO_STRUCT(stcTrgCfg);

    /*
     * If select an event(@ref en_event_src_t) to trigger ADC,
     * AOS must be enabled first.
     */
    PWC_Fcg0PeriphClockCmd(PWC_FCG0_PERIPH_PTDIS, Enable);

    /* Select EVT_TMR02_GCMA as ADC1 sequence A trigger source. */
    stcTrgCfg.u8Sequence = ADC_SEQ_A;
    stcTrgCfg.enTrgSel   = AdcTrgsel_TRGX0;
    stcTrgCfg.enInTrg0   = EVT_TMR01_GCMB;  // 20240704 需要修改成其他中断
    ADC_ConfigTriggerSrc(M4_ADC1, &stcTrgCfg);
    ADC_TriggerSrcCmd(M4_ADC1, ADC_SEQ_A, Enable);

    /* ADC1 sequence A scan ends to trigger ADC1 sequence B. */
    stcTrgCfg.u8Sequence = ADC_SEQ_B;
    stcTrgCfg.enTrgSel   = AdcTrgsel_TRGX1;
    stcTrgCfg.enInTrg1   = EVT_TMR01_GCMA;
    ADC_ConfigTriggerSrc(M4_ADC1, &stcTrgCfg);
    ADC_TriggerSrcCmd(M4_ADC1, ADC_SEQ_B, Enable);

    /* ADC1 sequence B scan ends to trigger ADC2 sequence A. */
    stcTrgCfg.u8Sequence = ADC_SEQ_A;
    stcTrgCfg.enTrgSel   = AdcTrgsel_TRGX0;
    stcTrgCfg.enInTrg0   = EVT_TMR01_GCMB; // 20240704 需要修改成其他中断
    ADC_ConfigTriggerSrc(M4_ADC2, &stcTrgCfg);
    ADC_TriggerSrcCmd(M4_ADC2, ADC_SEQ_A, Enable);

    /* ADC2 sequence A scan ends to trigger ADC2 sequence B. */
    stcTrgCfg.u8Sequence = ADC_SEQ_B;
    stcTrgCfg.enTrgSel   = AdcTrgsel_TRGX1;
    stcTrgCfg.enInTrg1   = EVT_TMR01_GCMA;
    ADC_ConfigTriggerSrc(M4_ADC2, &stcTrgCfg);
    ADC_TriggerSrcCmd(M4_ADC2, ADC_SEQ_B, Enable);
}

/**
 *******************************************************************************
 ** \brief  ADC interrupt configuration.
 **
 ** \note   ADC NVIC number: [Int000_IRQn, Int031_IRQn]
 **                          [Int116_IRQn, Int121_IRQn]
 **                          [Int142_IRQn]
 **
 ******************************************************************************/
//static void AdcIrqConfig(void)
//{
//    stc_irq_regi_conf_t stcAdcIrqCfg;

//    /* Config ADC1 sequence A interrupt */
//    stcAdcIrqCfg.enIntSrc    = INT_ADC1_EOCA;
//    stcAdcIrqCfg.enIRQn      = Int030_IRQn;
//    stcAdcIrqCfg.pfnCallback = &ADC1A_IrqHandler;
//    AdcIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_08);

//    /* Config ADC1 sequence B interrupt */
//    stcAdcIrqCfg.enIntSrc    = INT_ADC1_EOCB;
//    stcAdcIrqCfg.enIRQn      = Int116_IRQn;
//    stcAdcIrqCfg.pfnCallback = &ADC1B_IrqHandler;
//    AdcIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_06);

//    /* Config ADC2 sequence A interrupt */
//    stcAdcIrqCfg.enIntSrc    = INT_ADC2_EOCA;
//    stcAdcIrqCfg.enIRQn      = Int120_IRQn;
//    stcAdcIrqCfg.pfnCallback = &ADC2A_IrqHandler;
//    AdcIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_08);

//    /* Config ADC2 sequence B interrupt */
//    stcAdcIrqCfg.enIntSrc    = INT_ADC2_EOCB;
//    stcAdcIrqCfg.enIRQn      = Int142_IRQn;
//    AdcIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_06);
//}

//static void AdcIrqRegister(stc_irq_regi_conf_t *pstcCfg, uint32_t u32Priority)
//{
//    int16_t s16Vnum = pstcCfg->enIRQn;

//    if (((s16Vnum >= Int000_IRQn) && (s16Vnum <= Int031_IRQn)) ||
//        ((s16Vnum >= Int116_IRQn) && (s16Vnum <= Int120_IRQn)))
//    {
//        if (Ok != enIrqRegistration(pstcCfg))
//        {
//            return;
//        }
//    }
//    else if (Int142_IRQn == s16Vnum)
//    {
//        enShareIrqEnable(pstcCfg->enIntSrc);
//    }
//    else
//    {
//        return;
//    }
//    NVIC_ClearPendingIRQ(pstcCfg->enIRQn);
//    NVIC_SetPriority(pstcCfg->enIRQn, u32Priority);
//    NVIC_EnableIRQ(pstcCfg->enIRQn);
//}


void Timer0A_CallBack(void)
{

}


void Timer0B_CallBack(void)
{


}

#define TMR_INI_GCMA        (INT_TMR02_GCMA)
#define TMR_INI_GCMB        (INT_TMR02_GCMB)


/**
 *******************************************************************************
 ** \brief  Timer configuration, for generating event EVT_TMR02_GCMA every second.
 **
 ** \param  None.
 **
 ** \retval None.
 **
 ******************************************************************************/

////02 是慢速，100微秒
//static void Timer02Config(void)
//{
//    stc_tim0_base_init_t stcTimerCfg;
//    stc_clk_freq_t stcClkTmp;
////   uint32_t u32Pclk1;
//	  stc_irq_regi_conf_t stcIrqRegiConf;

//    MEM_ZERO_STRUCT(stcTimerCfg);
//    /* Get PCLK1. */
//    CLK_GetClockFreq(&stcClkTmp);
// //   u32Pclk1 = stcClkTmp.pclk1Freq;

//    /* Timer0 peripheral enable. */
//    PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM02, Enable);
//    /* Config register for channel A. */
//    stcTimerCfg.Tim0_CounterMode = Tim0_Sync;
//    stcTimerCfg.Tim0_SyncClockSource = Tim0_Pclk1;
//    stcTimerCfg.Tim0_ClockDivision = Tim0_ClkDiv0;//  64M
//    /* Tim0_CmpValue's type is uint16_t!!! Be careful!!! */
//    stcTimerCfg.Tim0_CmpValue = (uint16_t)(100*100u - 1u);   //100us
////	    stcTimerCfg.Tim0_CmpValue = (uint16_t)(u32Pclk1 / 1024u - 1u);
//    TIMER0_BaseInit(TMR_UNIT, Tim0_ChannelA, &stcTimerCfg);

//    /* Config register for channel B. */
//    stcTimerCfg.Tim0_CounterMode = Tim0_Sync;
//    stcTimerCfg.Tim0_SyncClockSource = Tim0_Pclk1;
//    stcTimerCfg.Tim0_ClockDivision = Tim0_ClkDiv0;//  64M
//    /* Tim0_CmpValue's type is uint16_t!!! Be careful!!! */
//    stcTimerCfg.Tim0_CmpValue = (uint16_t)(100*20u - 1u);   //20us
////	    stcTimerCfg.Tim0_CmpValue = (uint16_t)(u32Pclk1 / 1024u - 1u);
//    TIMER0_BaseInit(TMR_UNIT, Tim0_ChannelB, &stcTimerCfg);

//
//    /* Enable channel A interrupt */
//    TIMER0_IntCmd(TMR_UNIT,Tim0_ChannelA,Enable);
//    /* Register TMR_INI_GCMA Int to Vect.No.001 */
//    stcIrqRegiConf.enIRQn = Int060_IRQn;
//    /* Select I2C Error or Event interrupt function */
//    stcIrqRegiConf.enIntSrc = TMR_INI_GCMA;
//    /* Callback function */
//    stcIrqRegiConf.pfnCallback =&Timer0A_CallBack;
//    /* Registration IRQ */
//    enIrqRegistration(&stcIrqRegiConf);
//    /* Clear Pending */
//    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);
//    /* Set priority */
//    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_05);
//    /* Enable NVIC */
// //   NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);

//
//    /* Enable channel B interrupt */
//    TIMER0_IntCmd(TMR_UNIT,Tim0_ChannelB,Enable);
//    /* Register TMR_INI_GCMA Int to Vect.No.001 */
//    stcIrqRegiConf.enIRQn = Int061_IRQn;
//    /* Select I2C Error or Event interrupt function */
//    stcIrqRegiConf.enIntSrc = TMR_INI_GCMB;
//    /* Callback function */
//    stcIrqRegiConf.pfnCallback =&Timer0B_CallBack;
//    /* Registration IRQ */
//    enIrqRegistration(&stcIrqRegiConf);
//    /* Clear Pending */
//    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);
//    /* Set priority */
//    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_05);
//    /* Enable NVIC */
////    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);
//
//
//
//
//    /* Start timer0. */
//    TIMER0_Cmd(TMR_UNIT, Tim0_ChannelA, Enable);
//		int k=0;
//		while(k++<300);
//		TIMER0_Cmd(TMR_UNIT, Tim0_ChannelB, Enable);
//}



/**
 *******************************************************************************
 ** \brief  Timer configuration, for generating event EVT_TMR02_GCMA every second.
 **
 ** \param  None.
 **
 ** \retval None.
 **
 ******************************************************************************/
//快速 10微秒，用于采集返回
static void Timer01Config(void)
{
    stc_tim0_base_init_t stcTimerCfg;
    stc_clk_freq_t stcClkTmp;
//   uint32_t u32Pclk1;
//	  stc_irq_regi_conf_t stcIrqRegiConf;

    MEM_ZERO_STRUCT(stcTimerCfg);
    /* Get PCLK1. */
    CLK_GetClockFreq(&stcClkTmp);
//   u32Pclk1 = stcClkTmp.pclk1Freq;

    /* Timer0 peripheral enable. */
    PWC_Fcg2PeriphClockCmd(PWC_FCG2_PERIPH_TIM01, Enable);
    /* Config register for channel A. */
    stcTimerCfg.Tim0_CounterMode = Tim0_Sync;
    stcTimerCfg.Tim0_SyncClockSource = Tim0_Pclk1;
    stcTimerCfg.Tim0_ClockDivision = Tim0_ClkDiv2;//  64M
    /* Tim0_CmpValue's type is uint16_t!!! Be careful!!! */
    //最多降到5微秒，再低，序列A就不能工作，如果考虑A和B分开，可以考虑到5微秒
    //最终配置为10微秒，如果5微秒，可能出现采集不均匀
    stcTimerCfg.Tim0_CmpValue = (uint16_t)(50 * 10u - 1u); //20us
//	    stcTimerCfg.Tim0_CmpValue = (uint16_t)(u32Pclk1 / 1024u - 1u);
    TIMER0_BaseInit(M4_TMR01, Tim0_ChannelA, &stcTimerCfg);

    /* Config register for channel B. */
    stcTimerCfg.Tim0_CounterMode = Tim0_Sync;
    stcTimerCfg.Tim0_SyncClockSource = Tim0_Pclk1;
    stcTimerCfg.Tim0_ClockDivision = Tim0_ClkDiv2;//  64M
    /* Tim0_CmpValue's type is uint16_t!!! Be careful!!! */
    stcTimerCfg.Tim0_CmpValue = (uint16_t)(50 * 100u - 1u); //20us
//	    stcTimerCfg.Tim0_CmpValue = (uint16_t)(u32Pclk1 / 1024u - 1u);
    TIMER0_BaseInit(M4_TMR01, Tim0_ChannelB, &stcTimerCfg);


//    /* Enable channel A interrupt */
//    TIMER0_IntCmd(M4_TMR01,Tim0_ChannelA,Enable);
//    /* Register TMR_INI_GCMA Int to Vect.No.001 */
//    stcIrqRegiConf.enIRQn = Int062_IRQn;
//    /* Select I2C Error or Event interrupt function */
//    stcIrqRegiConf.enIntSrc = TMR_INI_GCMA;
//    /* Callback function */
//    stcIrqRegiConf.pfnCallback =&Timer0A_CallBack;
//    /* Registration IRQ */
//    enIrqRegistration(&stcIrqRegiConf);
//    /* Clear Pending */
//    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);
//    /* Set priority */
//    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_05);
//    /* Enable NVIC */
//   NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);

//
//    /* Enable channel B interrupt */
//    TIMER0_IntCmd(TMR_UNIT,Tim0_ChannelB,Enable);
//    /* Register TMR_INI_GCMA Int to Vect.No.001 */
//    stcIrqRegiConf.enIRQn = Int063_IRQn;
//    /* Select I2C Error or Event interrupt function */
//    stcIrqRegiConf.enIntSrc = TMR_INI_GCMB;
//    /* Callback function */
//    stcIrqRegiConf.pfnCallback =&Timer0B_CallBack;
//    /* Registration IRQ */
//    enIrqRegistration(&stcIrqRegiConf);
//    /* Clear Pending */
//    NVIC_ClearPendingIRQ(stcIrqRegiConf.enIRQn);
//    /* Set priority */
//    NVIC_SetPriority(stcIrqRegiConf.enIRQn, DDL_IRQ_PRIORITY_05);
//    /* Enable NVIC */
//    NVIC_EnableIRQ(stcIrqRegiConf.enIRQn);

    /* Start timer0. */
    TIMER0_Cmd(M4_TMR01, Tim0_ChannelA, Enable);
    int k = 0;
    while(k++ < 1000);
    TIMER0_Cmd(M4_TMR01, Tim0_ChannelB, Enable);
}

/**
 *******************************************************************************
 ** \brief IRQ callbacks.
 **
 ******************************************************************************/
void ADC1A_IrqHandler(void)
{
    if (Set == ADC_GetEocFlag(M4_ADC1, ADC_SEQ_A))
    {
//        ADC_GetAllData(M4_ADC1, m_au16Adc1Value, ADC1_CH_COUNT);
        ADC_ClrEocFlag(M4_ADC1, ADC_SEQ_A);
        m_u32AdcIrqFlag |= ADC1_SA_IRQ_BIT;
    }
}


//void ADC1B_IrqHandler(void)
//{

//    M4_ADC1->ISR &= (uint8_t)(~(0x1ul << ADC_SEQ_B));
//
//	  m_ReturnValue[2][m_ReturnCount[2] ] = M4_ADC1->DR1;
//	  m_ReturnCount[2]%=MAX_RE_AD;
//	  m_ReturnValue[3][m_ReturnCount[3] ] = M4_ADC1->DR3;
//	  m_ReturnCount[3]%=MAX_RE_AD;
//	  m_ReturnValue[1][m_ReturnCount[1]++ ] = M4_ADC1->DR13;
//	  m_ReturnCount[1]%=MAX_RE_AD;
//	  m_ReturnValue[6][m_ReturnCount[6]++ ] = M4_ADC1->DR15;
//	  m_ReturnCount[6]%=MAX_RE_AD;


//}

void ADC2A_IrqHandler(void)
{
    if (Set == ADC_GetEocFlag(M4_ADC2, ADC_SEQ_A))
    {
//        ADC_GetAllData(M4_ADC2, m_au16Adc2Value, ADC2_CH_COUNT);
        ADC_ClrEocFlag(M4_ADC2, ADC_SEQ_A);
        m_u32AdcIrqFlag |= ADC2_SA_IRQ_BIT;
    }
}

//void ADC2B_IrqHandler(void)
//{

//    M4_ADC2->ISR &= (uint8_t)(~(0x1ul << ADC_SEQ_B));

//	  m_ReturnValue[4][m_ReturnCount[4]++ ] = M4_ADC1->DR5;
//
//	  m_ReturnValue[5][m_ReturnCount[5]++ ] = M4_ADC1->DR7;
//
//	  m_ReturnValue[7][m_ReturnCount[7]++ ] = M4_ADC1->DR9;
//
//	  m_ReturnValue[0][m_ReturnCount[0]++ ] = M4_ADC1->DR11;

//

//}

/**
 *******************************************************************************
 ** \brief  Config the pin which is mapping the channel to analog or digit mode.
 **
 ******************************************************************************/
static void AdcSetChannelPinMode(const M4_ADC_TypeDef *ADCx,
                                 uint32_t u32Channel,
                                 en_pin_mode_t enMode)
{
    uint8_t u8ChIndex;
#if (ADC_CH_REMAP)
    uint8_t u8AdcPin;
#else
    uint8_t u8ChOffset = 0u;
#endif

    if (M4_ADC1 == ADCx)
    {
        u32Channel &= ADC1_PIN_MASK_ALL;
    }
    else
    {
        u32Channel &= ADC2_PIN_MASK_ALL;
#if (!ADC_CH_REMAP)
        u8ChOffset = 4u;
#endif
    }

    u8ChIndex = 0u;
    while (0u != u32Channel)
    {
        if (u32Channel & 0x1ul)
        {
#if (ADC_CH_REMAP)
            u8AdcPin = ADC_GetChannelPinNum(ADCx, u8ChIndex);
            AdcSetPinMode(u8AdcPin, enMode);
#else
            AdcSetPinMode((u8ChIndex + u8ChOffset), enMode);
#endif
        }

        u32Channel >>= 1u;
        u8ChIndex++;
    }
}

/**
 *******************************************************************************
 ** \brief  Set an ADC pin as analog input mode or digit mode.
 **
 ******************************************************************************/
static void AdcSetPinMode(uint8_t u8AdcPin, en_pin_mode_t enMode)
{
    en_port_t enPort = PortA;
    en_pin_t enPin   = Pin00;
    bool bFlag       = true;
    stc_port_init_t stcPortInit;

    MEM_ZERO_STRUCT(stcPortInit);
    stcPortInit.enPinMode = enMode;
    stcPortInit.enPullUp  = Disable;
//   stcPortInit.enPullUp  = Enable;

    switch (u8AdcPin)
    {
    case ADC1_IN0:
        enPort = PortA;
        enPin  = Pin00;
        break;

    case ADC1_IN1:
        enPort = PortA;
        enPin  = Pin01;
        break;

    case ADC1_IN2:
        enPort = PortA;
        enPin  = Pin02;
        break;

    case ADC1_IN3:
        enPort = PortA;
        enPin  = Pin03;
        break;

    case ADC12_IN4:
        enPort = PortA;
        enPin  = Pin04;
        break;

    case ADC12_IN5:
        enPort = PortA;
        enPin  = Pin05;
        break;

    case ADC12_IN6:
        enPort = PortA;
        enPin  = Pin06;
        break;

    case ADC12_IN7:
        enPort = PortA;
        enPin  = Pin07;
        break;

    case ADC12_IN8:
        enPort = PortB;
        enPin  = Pin00;
        break;

    case ADC12_IN9:
        enPort = PortB;
        enPin  = Pin01;
        break;

    case ADC12_IN10:
        enPort = PortC;
        enPin  = Pin00;
        break;

    case ADC12_IN11:
        enPort = PortC;
        enPin  = Pin01;
        break;

    case ADC1_IN12:
        enPort = PortC;
        enPin  = Pin02;
        break;

    case ADC1_IN13:
        enPort = PortC;
        enPin  = Pin03;
        break;

    case ADC1_IN14:
        enPort = PortC;
        enPin  = Pin04;
        break;

    case ADC1_IN15:
        enPort = PortC;
        enPin  = Pin05;
        break;

    default:
        bFlag = false;
        break;
    }

    if (true == bFlag)
    {
        PORT_Init(enPort, enPin, &stcPortInit);
    }
}
static void DmaConfig(void)
{
    DmaInitConfig();
    DmaIrqConfig();
}

/**
 *******************************************************************************
 ** \brief  DMA initial configuration.
 **
 ******************************************************************************/
static void DmaInitConfig(void)
{
    stc_dma_config_t stcDmaCfg;

    MEM_ZERO_STRUCT(stcDmaCfg);

//    stcDmaCfg.u16BlockSize   = ADC1_CH_COUNT;
    stcDmaCfg.u16BlockSize   = ADC1_SA_CHANNEL_COUNT;  //只需要4个

    stcDmaCfg.u16TransferCnt = 0u;
    stcDmaCfg.u32SrcAddr     = (uint32_t)(&M4_ADC1->DR4);
    stcDmaCfg.u32DesAddr     = (uint32_t)(&m_au16Adc1SaValue[4]);
    stcDmaCfg.u16DesRptSize  = ADC1_SA_CHANNEL_COUNT;
    stcDmaCfg.u16SrcRptSize  = ADC1_SA_CHANNEL_COUNT;
    stcDmaCfg.u32DmaLlp      = 0u;
    stcDmaCfg.stcSrcNseqCfg.u16Cnt    = 0u;
    stcDmaCfg.stcSrcNseqCfg.u32Offset = 0u;
    stcDmaCfg.stcDesNseqCfg.u16Cnt    = 0u;
    stcDmaCfg.stcDesNseqCfg.u32Offset = 0u;
    stcDmaCfg.stcDmaChCfg.enSrcInc    = AddressIncrease;
    stcDmaCfg.stcDmaChCfg.enDesInc    = AddressIncrease;
    stcDmaCfg.stcDmaChCfg.enSrcRptEn  = Enable;
    stcDmaCfg.stcDmaChCfg.enDesRptEn  = Enable;
    stcDmaCfg.stcDmaChCfg.enSrcNseqEn = Disable;
    stcDmaCfg.stcDmaChCfg.enDesNseqEn = Disable;
    stcDmaCfg.stcDmaChCfg.enTrnWidth  = Dma16Bit;
    stcDmaCfg.stcDmaChCfg.enLlpEn     = Disable;
    /* Enable DMA interrupt. */
    stcDmaCfg.stcDmaChCfg.enIntEn     = Enable;

    PWC_Fcg0PeriphClockCmd(ADC1_SA_DMA_PWC, Enable);
    DMA_InitChannel(ADC1_SA_DMA_UNIT, ADC1_SA_DMA_CH, &stcDmaCfg);
    DMA_Cmd(ADC1_SA_DMA_UNIT, Enable);
    DMA_ChannelCmd(ADC1_SA_DMA_UNIT, ADC1_SA_DMA_CH, Enable);
    DMA_ClearIrqFlag(ADC1_SA_DMA_UNIT, ADC1_SA_DMA_CH, TrnCpltIrq);
    /* AOS must be enabled to use DMA */
    /* AOS enabled at first. */
    /* If you have enabled AOS before, then the following statement is not needed. */
    PWC_Fcg0PeriphClockCmd(PWC_FCG0_PERIPH_PTDIS, Enable);
    DMA_SetTriggerSrc(ADC1_SA_DMA_UNIT, ADC1_SA_DMA_CH, ADC1_SA_DMA_TRGSRC);


    stcDmaCfg.u16BlockSize   = ADC1_SB_CHANNEL_COUNT;  //只需要4个
    stcDmaCfg.u16TransferCnt = 0u;
    stcDmaCfg.u32SrcAddr     = (uint32_t)(&M4_ADC1->DR0);
    stcDmaCfg.u32DesAddr = (uint32_t)(&m_au16Adc1SbValue[0]);
    stcDmaCfg.u16DesRptSize  = ADC1_SB_CHANNEL_COUNT;
    stcDmaCfg.u16SrcRptSize  = ADC1_SB_CHANNEL_COUNT;
    PWC_Fcg0PeriphClockCmd(ADC1_SB_DMA_PWC, Enable);
    DMA_InitChannel(ADC1_SB_DMA_UNIT, ADC1_SB_DMA_CH, &stcDmaCfg);
    DMA_Cmd(ADC1_SB_DMA_UNIT, Enable);
    DMA_ChannelCmd(ADC1_SB_DMA_UNIT, ADC1_SB_DMA_CH, Enable);
    DMA_ClearIrqFlag(ADC1_SB_DMA_UNIT, ADC1_SB_DMA_CH, TrnCpltIrq);
    DMA_SetTriggerSrc(ADC1_SB_DMA_UNIT, ADC1_SB_DMA_CH, ADC1_SB_DMA_TRGSRC);



    stcDmaCfg.u16BlockSize  = ADC2_SA_CHANNEL_COUNT;
    stcDmaCfg.u32SrcAddr    = (uint32_t)(&M4_ADC2->DR4);
    stcDmaCfg.u32DesAddr    = (uint32_t)(&m_au16Adc2SaValue[4]);
    stcDmaCfg.u16DesRptSize = ADC2_SA_CHANNEL_COUNT;
    stcDmaCfg.u16SrcRptSize = ADC2_SA_CHANNEL_COUNT;
    PWC_Fcg0PeriphClockCmd(ADC2_SA_DMA_PWC, Enable);
    DMA_InitChannel(ADC2_SA_DMA_UNIT, ADC2_SA_DMA_CH, &stcDmaCfg);
    DMA_Cmd(ADC2_SA_DMA_UNIT, Enable);
    DMA_ChannelCmd(ADC2_SA_DMA_UNIT, ADC2_SA_DMA_CH, Enable);
    DMA_ClearIrqFlag(ADC2_SA_DMA_UNIT, ADC2_SA_DMA_CH, TrnCpltIrq);
    DMA_SetTriggerSrc(ADC2_SA_DMA_UNIT, ADC2_SA_DMA_CH, ADC2_SA_DMA_TRGSRC);

    stcDmaCfg.u16BlockSize  = ADC2_SA_CHANNEL_COUNT;
    stcDmaCfg.u32SrcAddr    = (uint32_t)(&M4_ADC2->DR0);
    stcDmaCfg.u32DesAddr = (uint32_t)(&m_au16Adc2SbValue[0]);
    stcDmaCfg.u16DesRptSize = ADC2_SB_CHANNEL_COUNT;
    stcDmaCfg.u16SrcRptSize = ADC2_SB_CHANNEL_COUNT;

    PWC_Fcg0PeriphClockCmd(ADC2_SB_DMA_PWC, Enable);
    DMA_InitChannel(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, &stcDmaCfg);
    DMA_Cmd(ADC2_SB_DMA_UNIT, Enable);
    DMA_ChannelCmd(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, Enable);
    DMA_ClearIrqFlag(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, TrnCpltIrq);
    DMA_SetTriggerSrc(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, ADC2_SB_DMA_TRGSRC);
}

/**
 *******************************************************************************
 ** \brief  DMA interrupt configuration.
 **
 ** \note   DMA NVIC number: [Int000_IRQn, Int031_IRQn]
 **                          [Int038_IRQn, Int043_IRQn]
 **                          [Int129_IRQn]
 **
 ******************************************************************************/
static void DmaIrqConfig(void)
{
    stc_irq_regi_conf_t stcAdcIrqCfg;

    stcAdcIrqCfg.enIntSrc    = ADC1_SA_DMA_IRQ_NUM;
    stcAdcIrqCfg.enIRQn      = Int030_IRQn;
    stcAdcIrqCfg.pfnCallback = &ADC1_SA_DMA_INT_CB;
    DmaIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_13);

    stcAdcIrqCfg.enIntSrc    = ADC1_SB_DMA_IRQ_NUM;
    stcAdcIrqCfg.enIRQn      = Int031_IRQn;
    stcAdcIrqCfg.pfnCallback = &ADC1_SB_DMA_INT_CB;
    DmaIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_04);

    stcAdcIrqCfg.enIntSrc    = ADC2_SA_DMA_IRQ_NUM;
    stcAdcIrqCfg.enIRQn      = Int040_IRQn;
    stcAdcIrqCfg.pfnCallback = &ADC2_SA_DMA_INT_CB;
    DmaIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_13);

    stcAdcIrqCfg.enIntSrc    = ADC2_SB_DMA_IRQ_NUM;
    stcAdcIrqCfg.enIRQn      = Int041_IRQn;
    stcAdcIrqCfg.pfnCallback = &ADC2_SB_DMA_INT_CB;
    DmaIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_04);

//    stcAdcIrqCfg.enIntSrc    = ADC2_SB_DMA_IRQ_NUM;
//    stcAdcIrqCfg.enIRQn      = Int129_IRQn;
//    stcAdcIrqCfg.pfnCallback = &ADC2_SB_DMA_INT_CB;
//    DmaIrqRegister(&stcAdcIrqCfg, DDL_IRQ_PRIORITY_05);
}

/**
 *******************************************************************************
 ** \brief  DMA IRQ register function.
 **
 ******************************************************************************/
static void DmaIrqRegister(stc_irq_regi_conf_t *pstcCfg, uint32_t u32Priority)
{
    int16_t s16Vnum = pstcCfg->enIRQn;

    if (((s16Vnum >= Int000_IRQn) && (s16Vnum <= Int031_IRQn)) ||
            ((s16Vnum >= Int038_IRQn) && (s16Vnum <= Int043_IRQn)))
    {
        if (Ok != enIrqRegistration(pstcCfg))
        {
            return;
        }
    }
    else if (Int129_IRQn == s16Vnum)
    {
        enShareIrqEnable(pstcCfg->enIntSrc);
    }
    else
    {
        return;
    }
    NVIC_ClearPendingIRQ(pstcCfg->enIRQn);
    NVIC_SetPriority(pstcCfg->enIRQn, u32Priority);
    NVIC_EnableIRQ(pstcCfg->enIRQn);
}

/**
 *******************************************************************************
 ** \brief DMA IRQ callbacks.
 **
 ******************************************************************************/
void IRQ030_Handler(void)
//void Dma1Btc0_IrqHandler(void)
{
//    LED_ON();
//    DMA_ClearIrqFlag(ADC1_SA_DMA_UNIT, ADC1_SA_DMA_CH, BlkTrnCpltIrq);
    ADC1_SA_DMA_UNIT->INTCLR1 |= (1ul << (ADC1_SA_DMA_CH + (16U)));
	
	
    m_AllValue[m_AllValueCount][0] = m_au16Adc1SaValue[4];
    m_AllValue[m_AllValueCount][1] = m_au16Adc1SaValue[5];
    m_AllValue[m_AllValueCount][2] = m_au16Adc1SaValue[6];
    m_AllValue[m_AllValueCount][3] = m_au16Adc1SaValue[7];
    m_AllValue[m_AllValueCount][4] = m_au16Adc1SaValue[8];


    //下面的拷贝函数有问题，原因没找到，暂时用上面的代码，下面的程序执行时间很短，直接调用指令就行，不需要调用函数
//	  memcpy((void *)(&m_AllValue[m_AllValueCount][0]),(void *)(&m_au16Adc1SaValue[2]),7);

//	  LED_OFF();
//	m_u32AdcDmaIrqFlag |= ADC1_SA_DMA_IRQ_BIT;
}
void IRQ031_Handler(void)
//void Dma1Btc1_IrqHandler(void)
{
// LED_ON();
 // 	DMA_ClearIrqFlag(ADC1_SB_DMA_UNIT, ADC1_SB_DMA_CH, BlkTrnCpltIrq);
    ADC1_SB_DMA_UNIT->INTCLR1 |= (1ul << (ADC1_SB_DMA_CH + (16U)));

    m_ReturnValue[m_CurrentCount][0] = m_au16Adc1SbValue[0];
    m_ReturnValue[m_CurrentCount][1] = m_au16Adc1SbValue[1];
    m_OutVoltage[m_CurrentCount][3] = m_au16Adc1SbValue[2];
    m_OutVoltage[m_CurrentCount][1] = m_au16Adc1SbValue[3];
	
    LineStatus.m_OutVoltage[3] = m_au16Adc1SbValue[2];
    LineStatus.m_OutVoltage[1] = m_au16Adc1SbValue[3];
 	

    //  memcpy((void *)(&m_ReturnValue[m_CurrentCount][0]),(void *)(&m_au16Adc1SbValue[0]),2uL);//


//  LED_OFF();

}
extern void CheckShortInt(void);
void IRQ040_Handler(void)
//void Dma1Btc2_IrqHandler(void)
{
//	  LED_ON();
//    DMA_ClearIrqFlag(ADC2_SA_DMA_UNIT, ADC2_SA_DMA_CH, BlkTrnCpltIrq);
    ADC2_SA_DMA_UNIT->INTCLR1 |= (1ul << (ADC2_SA_DMA_CH + (16U)));

	
    m_AllValue[m_AllValueCount][5]  = m_au16Adc2SaValue[4];
    m_AllValue[m_AllValueCount][6]  = m_au16Adc2SaValue[5];
    m_AllValue[m_AllValueCount][7]  = m_au16Adc2SaValue[6];


//	  memcpy((void *)(&m_AllValue[m_AllValueCount][7]),(void *)m_au16Adc2SaValue,5uL);

    /*
    ADC1:
    AD_DZ1  1回路探头返回电流  ADC12_IN11
    AD_DZ2  2回路探头返回电流  ADC1_IN2

    I_IN1   1回路高端电流      ADC1_IN12   0
    AD_DZ5  1回路低端电流      ADC1_IN13   1
    AD_DZ8  4回路低端电流      ADC1_IN15		2
    I_IN2   2回路高端电流      ADC1_IN3			3
    AD_DZ6  2回路低端电流      ADC1_IN1			4
    I_IN8   4回路电压          ADC1_IN14		5
    I_IN6   2回路电压          ADC1_IN0			6


    ADC2:
    AD_DZ3  3回路探头返回电流  ADC12_IN5
    AD_DZ4  4回路探头返回电流  ADC12_IN8
		
    I_IN4   4回路高端电流      ADC12_IN9		7
    I_IN3   3回路高端电流      ADC12_IN6		8
    AD_DZ7  3回路低端电流      ADC12_IN7		9
    I_IN5   1回路电压          ADC12_IN10		10
    I_IN7   3回路电压          ADC12_IN4		11


    */



    LineStatus.m_HighCurrent[0] = m_AllValue[m_AllValueCount][0];
    LineStatus.m_HighCurrent[1] = m_AllValue[m_AllValueCount][3];
    LineStatus.m_HighCurrent[2] = m_AllValue[m_AllValueCount][6];
    LineStatus.m_HighCurrent[3] = m_AllValue[m_AllValueCount][5];

    LineStatus.m_LowCurrent[0] = m_AllValue[m_AllValueCount][1];
    LineStatus.m_LowCurrent[1] = m_AllValue[m_AllValueCount][4];
    LineStatus.m_LowCurrent[2] = m_AllValue[m_AllValueCount][7];
    LineStatus.m_LowCurrent[3] = m_AllValue[m_AllValueCount][2];




    m_AllValueCount++;
    m_AllValueCount %= MAX_AllVALUE_BUFF;




//    CheckShortInt();
    //  LED_OFF();

}
//uint16 GetCurrent(uint8 channel)
//{
//	//i*0.47欧姆/100欧姆*499欧姆=电压
//	//i=(readvalue*3300 /4096/499*100/0.47
//	//i= read*3300*100*100/47/4096/500;
//	//i=read*3300*20/47/4096
//	//i=read*34/100   mA
//
// // return m_OverloadValue[m_OverloadCount][ReturnCurrentTab[channel]]*34/50;
//}
//uint16 GetCurrent(uint8 channel)
//{
//    //i*0.47欧姆/100欧姆*499欧姆=电压
//    //i=(readvalue*3300 /4096/499*100/0.47
//    //i= read*3300*100*100/47/4096/500;
//    //i=read*3300*20/47/4096
//    //i=read*34/100   mA

//	//得到实时的电流，321/548是快速估算，加快速度
//    return LineStatus.ShortRealHighCurrent[channel]*321/548;
//}


void IRQ041_Handler(void)
{
//LED_ON();
//    DMA_ClearIrqFlag(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, BlkTrnCpltIrq);
    ADC2_SB_DMA_UNIT->INTCLR1 |= (1ul << (ADC2_SB_DMA_CH + (16U)));
//    m_u32AdcDmaIrqFlag |= ADC2_SB_DMA_IRQ_BIT;
//   TEST_TOGGLE();
//	  m_au16Adc2SbValue[4]=M4_ADC2->DR4;
//	  m_au16Adc2SbValue[5]=M4_ADC2->DR5;
//	  m_au16Adc2SbValue[6]=M4_ADC2->DR6;
//	  m_au16Adc2SbValue[7]=M4_ADC2->DR7;
//

	
    m_ReturnValue[m_CurrentCount][2]  = m_au16Adc2SbValue[0];
    m_ReturnValue[m_CurrentCount][3]  = m_au16Adc2SbValue[1];
    m_OutVoltage[m_CurrentCount][0]   = m_au16Adc2SbValue[2];
    m_OutVoltage[m_CurrentCount++][2] = m_au16Adc2SbValue[3];
	
    LineStatus.m_OutVoltage[0] = m_au16Adc2SbValue[2];
    LineStatus.m_OutVoltage[2] = m_au16Adc2SbValue[3];
 
//	  memcpy((void *)(&m_ReturnValue[m_CurrentCount++][2]),(void *)(&m_au16Adc2SbValue[0]),2uL);

//     TEST_TOGGLE();
	
//LED_OFF();


}

//void Dma1Btc3_IrqHandler(void)
//{
//    DMA_ClearIrqFlag(ADC2_SB_DMA_UNIT, ADC2_SB_DMA_CH, BlkTrnCpltIrq);
////    m_u32AdcDmaIrqFlag |= ADC2_SB_DMA_IRQ_BIT;
//	//LED_ON();
//	  memcpy((void *)(&m_ReturnValue[m_CurrentCount++][4]),(void *)m_au16Adc2SbValue,8uL);
////LED_OFF();

//
//}



/************************ (C) COPYRIGHT JYW *********END OF FILE****/
