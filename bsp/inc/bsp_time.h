/*!
  * @file ..\bsp\inc\bsp_time.h
  * @brief 定义并初始化使用用到的定时器
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-28
  */
#ifndef __BSP_TIME_H__
#define __BSP_TIME_H__

#include "hc32_ddl.h"
#include "hc32f46x_timer6.h"


/*! 
  * @brief TIMERA unit and clock definition 
  */
#define TIMERA_UNIT1                    (M4_TMRA1)
#define TIMERA_UNIT1_CLOCK              (PWC_FCG2_PERIPH_TIMA1)
#define TIMERA_UNIT1_CMP_INT            (INT_TMRA1_CMP)

#define TIMERA_UNIT2                    (M4_TMRA2)
#define TIMERA_UNIT2_CLOCK              (PWC_FCG2_PERIPH_TIMA2)
#define TIMERA_UNIT2_CMP_INT            (INT_TMRA2_CMP)
/*!
  * @brief TIMERA channel 1 Port/Pin definition 
  */
#define TIMERA_UNIT2_CH1                (TimeraCh1)
/*!
  * @brief TIMERA channel 5 Port/Pin definition 
  */
#define TIMERA_UNIT1_CH5                (TimeraCh5)


/*!
  * @brief Define Timer Unit for example 
  */
#define TMR0_UNIT2                      (M4_TMR02)
#define TMR02_INI_GCMA                  (INT_TMR02_GCMA)
#define TMR02_INI_GCMB                  (INT_TMR02_GCMB)

#define TMR0_UNIT1                      (M4_TMR01)
#define TMR01_INI_GCMA                  (INT_TMR01_GCMA)
#define TMR01_INI_GCMB                  (INT_TMR01_GCMB)

void TimeraUnit1Config(void);
void TimeraUnit1EightConfig(void);
void TimeraUnit2Config(void);
void TimeraUnit3Config(void);
void TimeraUnit4Config(void);
void TimeraUnit5Config(void);
void SetTimerA(uint8_t  channel, uint8_t on);
void ClearTimerA(uint8_t  channel);
void TimeraUnitConfig(uint8_t channel,IRQn_Type IRQn);

void Timer02Config(void);
void Timer01Config(void);

void CompareConfigTimer6(void);
//void Timer0Config(void);

#endif	/*! __BSP_TIME_H__ */

/************************ (C) COPYRIGHT JYW *********END OF FILE****/
