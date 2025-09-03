/*!
  * @file ..\bsp\bsp_gpio.c
  * @brief 定义并初始化使用用到的gpio
  * @details
  * @author code
  * @version v1.0
  * @date 2021-05-27
  */

#include "bsp_gpio.h"
#include "System.h"
/*!
  * @brief 初始化端口参数
  * @param None
  * @retval None
  */
  
  
  uint8_t MBusGetType(void);


//#define CTL_L1_PORT          PortB
//#define CTL_L1_PIN           Pin06
//#define CTL_M1_PORT          PortB
//#define CTL_M1_PIN           Pin07
//#define CTL_H1_PORT          PortC
//#define CTL_H1_PIN           Pin14


void InitConPort(void)
{
    stc_port_init_t stcPortInit;

    /* configuration structure initialization */
    MEM_ZERO_STRUCT(stcPortInit);

    stcPortInit.enPinMode = Pin_Mode_Out;
    stcPortInit.enExInt = Enable;
    stcPortInit.enPullUp = Enable;

    PORT_Init(CTL_L1_PORT, CTL_L1_PIN, &stcPortInit);
    PORT_Init(CTL_M1_PORT, CTL_M1_PIN, &stcPortInit);
    PORT_Init(CTL_H1_PORT, CTL_H1_PIN, &stcPortInit);
    CH1_LOW_OUT();	

	
	
    PORT_Init(CTL_L2_PORT, CTL_L2_PIN, &stcPortInit);
    PORT_Init(CTL_M2_PORT, CTL_M2_PIN, &stcPortInit);
    PORT_Init(CTL_H2_PORT, CTL_H2_PIN, &stcPortInit);
    CH2_LOW_OUT();	

    PORT_Init(CTL_L3_PORT, CTL_L3_PIN, &stcPortInit);
    PORT_Init(CTL_M3_PORT, CTL_M3_PIN, &stcPortInit);
    PORT_Init(CTL_H3_PORT, CTL_H3_PIN, &stcPortInit);
    CH3_LOW_OUT();	


    PORT_Init(CTL_L4_PORT, CTL_L4_PIN, &stcPortInit);
    PORT_Init(CTL_M4_PORT, CTL_M4_PIN, &stcPortInit);
    PORT_Init(CTL_H4_PORT, CTL_H4_PIN, &stcPortInit);
    CH4_LOW_OUT();	

// 
//    CH1_DISABLE();
//    CH2_DISABLE();
//    CH3_DISABLE();
//    CH4_DISABLE();

}





void AddressPortInit(void)
{
    stc_port_init_t stcPortInit;

    /* configuration structure initialization */
    MEM_ZERO_STRUCT(stcPortInit);

    stcPortInit.enPinMode = Pin_Mode_In;
    stcPortInit.enExInt = Disable;
	// 加入上拉
    stcPortInit.enPullUp = Enable;


    PORT_Init(ADDRESS1_PORT, ADDRESS1_PIN, &stcPortInit);
    PORT_Init(ADDRESS2_PORT, ADDRESS2_PIN, &stcPortInit);
}

	
void PortInit(void)
{
//	uint8_t type;
    M4_PORT->PWPR = 0xA501u;    ///< GPIO寄存器写使能
//    M4_PORT->PCRA1_f.POUTE = 0x1;

    /*! PB04 JTAG nTRST特殊功能解除,pb3 jtdo 功能解除 */
    M4_PORT->PSPCR &= ~(1 << 4 | 1<<3  |1 << 2);
    //初始化4个回路的输出口
    PORT_Unlock();	
	  InitConPort();
    PORT_Unlock();	

	
	//使能10V控制
    M4_PORT->PCRC14_f.DDIS = 0;
    M4_PORT->PCRC14_f.PUU = Enable; ///< 上拉使能 <PC14>
    M4_PORT->PCRC14_f.POUTE = 0x1;  ///< 输出允许
	
	  AddressPortInit();
    PORT_Unlock();	
	
    /*! 运行状态指示LED */
    M4_PORT->PCRC15_f.DDIS = 0;
    M4_PORT->PCRC15_f.PUU = Enable; ///< 上拉使能 <PC15>
    M4_PORT->PCRC15_f.POUTE = 0x1;  ///< 输出允许

    /*! 测试用状态指示 PH2 */
    M4_PORT->PCRH2_f.DDIS = 0;
    M4_PORT->PCRH2_f.PUU = Enable; ///< 上拉使能 
    M4_PORT->PCRH2_f.POUTE = 0x1;  ///< 输出允许



	

	
    /*! 回路输入、输出控制 */
	
//    M4_PORT->PCRB4_f.PUU = Enable;  ///< <PA01>
//	M4_PORT->PCRB5_f.PUU = Enable;  ///< <PA01>
//	M4_PORT->PCRB6_f.PUU = Enable;  ///< <PA01>
//	M4_PORT->PCRB7_f.PUU = Enable;  ///< <PA01>
	    /*! 气体输出控制 */
    /*! 端口串口功能配置 */
//    M4_PORT->PFSRC13_f.FSEL = 36u;  ///< UART4 RX <PC13>
//    M4_PORT->PFSRH2_f.FSEL = 37u;   ///< UART4 TX <PH02>



#if BOARD_2024
    M4_PORT->PFSRC13_f.FSEL = 32u;  ///< UART3 RX <PC13>
    M4_PORT->PFSRH2_f.FSEL = 33u;   ///< UART3 TX <PH02>
#else
    

    
    M4_PORT->PFSRA10_f.FSEL = 37u;  ///< UART RX <PA10>
    M4_PORT->PFSRA9_f.FSEL = 36u;   ///< UART TX <PA09>
    M4_PORT->PCRA9_f.NOD = 1; ///输出oc门
    M4_PORT->PCRA9_f.PUU = 1; ///输出oc门
		
		
		
//配置485使能		
    M4_PORT->PCRA11_f.DDIS = 0;
    M4_PORT->PCRA11_f.PUU = Enable; ///< 上拉使能 <A11>
    M4_PORT->PCRA11_f.POUTE = 0x1;  ///< 输出允许
		
		
#endif		


    M4_PORT->PWPR = 0xA500u;    ///< GPIO寄存器写禁止
}

/*!
  * @brief 获取回路板地址
  * @param None
  * @retval addr 地址号
  */
//uint8_t MBusGetAddr(void)
//{
//	uint8_t  i = 0;
//	uint32_t addr = 0;
//    uint32_t tmp = 0;	
//	do
//	{
//		addr = (M4_PORT->PIDRB >> 4) & 0x0F;
//		if(addr == tmp)
//		{
//			i++;
//		}
//		tmp = addr;
//	}while(i < 10);
//	
//	return (uint8_t)addr;
//}




/************************ (C) COPYRIGHT JYW *********END OF FILE****/
