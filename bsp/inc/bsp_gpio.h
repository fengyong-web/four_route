/*!
  * @file ..\bsp\inc\bsp_gpio.h
  * @brief 定义并初始化使用用到的gpio
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-27
  */
#ifndef __BSP_GPIO_H__
#define __BSP_GPIO_H__

#include "hc32_ddl.h"

/*!
  * @brief 总线IO定义
  */
//#define BUS1_EN_PORT		            (PortA)
//#define BUS1_EN_PIN                     (Pin01)
//#define BUS2_EN_PORT		            (PortB)
//#define BUS2_EN_PIN			            (Pin00)

//#define BUS1_EN_ENABLE()	            (M4_PORT->POSRA |= (1 << 1))
//#define BUS1_EN_DISABLE()	            (M4_PORT->PORRA |= (1 << 1))
//#define BUS2_EN_ENABLE()	            (M4_PORT->POSRB |= (1 << 0))
//#define BUS2_EN_DISABLE()	            (M4_PORT->PORRB |= (1 << 0))

//#define BUS1_CAPTURE_PORT               (PortA)
//#define BUS1_CAPTURE_PIN                (Pin02)
//#define BUS1_CURRENT_PORT               (PortA)
//#define BUS1_CURRENT_PIN                (Pin04)
//#define BUS2_CURRENT_PORT               (PortA)
//#define BUS2_CURRENT_PIN                (Pin06)
//#define BUS2_CAPTURE_PORT               (PortB)
//#define BUS2_CAPTURE_PIN                (Pin01)

//#define BUS1_SHORT_PORT                 (PortA)
//#define BUS1_SHORT_PIN                  (Pin03)
//#define BUS2_SHORT_PORT                 (PortA)
//#define BUS2_SHORT_PIN                  (Pin05)

/*!
  * @brief USART RX Port/Pin definition 
  */
/* USART RX Port/Pin definition */
#define USART_RX_PORT                   (PortC)
#define USART_RX_PIN                    (Pin13)
#define USART_RX_FUNC                   (Func_Usart3_Rx)

/* USART TX Port/Pin definition */
#define USART_TX_PORT                   (PortH)
#define USART_TX_PIN                    (Pin02)
#define USART_TX_FUNC                   (Func_Usart3_Tx)


#define   EN_10V_PORT   PortC
#define   EN_10V_PIN    Pin14
#define   EN_10V_ON()                        (M4_PORT->POSRC |= (1 << 14))
#define   EN_10V_OFF()                       (M4_PORT->PORRC |= (1 << 14))

#define   ADDRESS1_PORT  PortB
#define   ADDRESS1_PIN   Pin14	
#define   ADDRESS2_PORT  PortB
#define   ADDRESS2_PIN   Pin13

#define   READ_ADDRESS1    (M4_PORT->PIDRB & (1<<14))
#define   READ_ADDRESS2    (M4_PORT->PIDRB & (1<<13))




/*!
  * @brief TIMERA channel 1 Port/Pin definition 
  */
#define TIMERA_UNIT2_CH1                (TimeraCh1)
#define TIMERA_UNIT2_CH1_PORT           (PortA)
#define TIMERA_UNIT2_CH1_PIN            (Pin00)
#define TIMERA_UNIT2_CH1_FUNC           (Func_Tima0)
/*!
  * @brief TIMERA channel 5 Port/Pin definition 
  */
#define TIMERA_UNIT1_CH5                (TimeraCh5)
#define TIMERA_UNIT1_CH5_PORT           (PortA)
#define TIMERA_UNIT1_CH5_PIN            (Pin07)
#define TIMERA_UNIT1_CH5_FUNC           (Func_Tima0)


#define  HIGH_DELAY    15  //低电平到高电平的延时
#define  LOW_DELAY     15  //高电平到低电平

#define LED_TOGGLE()                    (M4_PORT->POTRC |= (1 << 15))
#define LED_ON()                        (M4_PORT->PORRC |= (1 << 15))
#define LED_OFF()                       (M4_PORT->POSRC |= (1 << 15))
#define RS485_DE_SEND()                 (M4_PORT->POSRA |= (1 << 11))
#define RS485_DE_RECEIVE()              (M4_PORT->PORRA |= (1 << 11))

#define TEST_TOGGLE()                    (M4_PORT->POTRH |= (1 << 2))
#define TEST_ON()                        (M4_PORT->POSRH |= (1 << 2))
#define TEST_OFF()                       (M4_PORT->PORRH |= (1 << 2))



//通道1
#define CTL_L1_PORT          PortB
#define CTL_L1_PIN           Pin06
#define CTL_M1_PORT          PortB
#define CTL_M1_PIN           Pin05
#define CTL_H1_PORT          PortB
#define CTL_H1_PIN           Pin07
#define L1PORT_1()        {    M4_PORT->POSRB |= (1 << 6);}              
#define L1PORT_0()        {    M4_PORT->PORRB |= (1 << 6);}                   
#define M1PORT_1()        {    M4_PORT->POSRB |= (1 << 5);}                                     
#define M1PORT_0()        {    M4_PORT->PORRB |= (1 << 5);}                        
#define H1PORT_1()        {    M4_PORT->POSRB |= (1 << 7);}                                     
#define H1PORT_0()        {    M4_PORT->PORRB |= (1 << 7);}                        

#define CH1_HIGH_OUT()       {M1PORT_0();L1PORT_0();for(int k=0;k<HIGH_DELAY;k++);H1PORT_0();}
#define CH1_LOW_OUT()        {M1PORT_0();H1PORT_1();for(int k=0;k<LOW_DELAY;k++);L1PORT_1();}

//#define CH1_TURN_OUT()       {M4_PORT->POTRB |= (1 << 7);  M4_PORT->POTRB |= (1 << 6);M1PORT_0();}
#define CH1_ENABLE()					{L1PORT_0();H1PORT_0(); M1PORT_0();     }
#define CH1_DISABLE()         {L1PORT_0();H1PORT_1(); M1PORT_1();     }    //L=0,H=1,M=1 


//通道2
#define CTL_L2_PORT          PortB
#define CTL_L2_PIN           Pin03
#define CTL_M2_PORT          PortD
#define CTL_M2_PIN           Pin02
#define CTL_H2_PORT          PortB
#define CTL_H2_PIN           Pin04
#define L2PORT_1()        {    M4_PORT->POSRB |= (1 << 3);}              
#define L2PORT_0()        {    M4_PORT->PORRB |= (1 << 3);}                   
#define M2PORT_1()        {    M4_PORT->POSRD |= (1 << 2);}                                     
#define M2PORT_0()        {    M4_PORT->PORRD |= (1 << 2);}                        
#define H2PORT_1()        {    M4_PORT->POSRB |= (1 << 4);}                                     
#define H2PORT_0()        {    M4_PORT->PORRB |= (1 << 4);}                        

#define CH2_HIGH_OUT()       {M2PORT_0();L2PORT_0();for(int k=0;k<HIGH_DELAY;k++);H2PORT_0();}
#define CH2_LOW_OUT()        {M2PORT_1();H2PORT_1();for(int k=0;k<HIGH_DELAY;k++);L2PORT_1();}

#define CH2_ENABLE()					{L2PORT_0();H2PORT_0(); M2PORT_0();     }
#define CH2_DISABLE()         {L2PORT_0();H2PORT_1(); M2PORT_1();     }    //L=0,H=1,M=1 



//通道3
#define CTL_L3_PORT          PortC
#define CTL_L3_PIN           Pin11
#define CTL_M3_PORT          PortC
#define CTL_M3_PIN           Pin10
#define CTL_H3_PORT          PortC
#define CTL_H3_PIN           Pin12
#define L3PORT_1()        {    M4_PORT->POSRC |= (1 << 11);}              
#define L3PORT_0()        {    M4_PORT->PORRC |= (1 << 11);}                   
#define M3PORT_1()        {    M4_PORT->POSRC |= (1 << 10);}                                     
#define M3PORT_0()        {    M4_PORT->PORRC |= (1 << 10);}                        
#define H3PORT_1()        {    M4_PORT->POSRC |= (1 << 12);}                                     
#define H3PORT_0()        {    M4_PORT->PORRC |= (1 << 12);}                        

#define CH3_HIGH_OUT()       {M3PORT_0();L3PORT_0();for(int k=0;k<HIGH_DELAY;k++);H3PORT_0();}
#define CH3_LOW_OUT()        {M3PORT_1();H3PORT_1();for(int k=0;k<HIGH_DELAY;k++);L3PORT_1();}

#define CH3_ENABLE()					{L3PORT_0();H3PORT_0(); M3PORT_0();     }
#define CH3_DISABLE()         {L3PORT_0();H3PORT_1(); M3PORT_1();     }    //L=0,H=1,M=1 

//通道4
#define CTL_L4_PORT          PortB
#define CTL_L4_PIN           Pin10
#define CTL_M4_PORT          PortB
#define CTL_M4_PIN           Pin12
#define CTL_H4_PORT          PortB
#define CTL_H4_PIN           Pin02
#define L4PORT_1()        {    M4_PORT->POSRB |= (1 << 10);}              
#define L4PORT_0()        {    M4_PORT->PORRB |= (1 << 10);}                   
#define M4PORT_1()        {    M4_PORT->POSRB |= (1 << 12);}                                     
#define M4PORT_0()        {    M4_PORT->PORRB |= (1 << 12);}                        
#define H4PORT_1()        {    M4_PORT->POSRB |= (1 << 2);}                                     
#define H4PORT_0()        {    M4_PORT->PORRB |= (1 << 2);}                        

#define CH4_HIGH_OUT()       {M4PORT_0();L4PORT_0();for(int k=0;k<HIGH_DELAY;k++);H4PORT_0();}
#define CH4_LOW_OUT()        {M4PORT_1();H4PORT_1();for(int k=0;k<HIGH_DELAY;k++);L4PORT_1();}
#define CH4_ENABLE()					{L4PORT_0();H4PORT_0(); M4PORT_0();     }
#define CH4_DISABLE()         {L4PORT_0();H4PORT_1(); M4PORT_1();     }    //L=0,H=1,M=1 













void PortInit(void);
//uint8_t MBusGetAddr(void);

#endif	/*! __BSP_GPIO_H__ */

/************************ (C) COPYRIGHT JYW *********END OF FILE****/
