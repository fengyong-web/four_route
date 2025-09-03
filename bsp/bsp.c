/*!
  * @file ..\bsp\bsp.c
  * @brief 硬件底层驱动程序的主文件
  * @details 初始化系统外设
  * @author code
  * @version v1.0
  * @date 2021-05-28
  */

#include "bsp.h"
#include "bus.h"

extern void AdcConfig(void);



/*!
  * @brief Local function prototypes ('static')
  */
void TimeraUnit6Config(void);  
extern void MBusCommunionCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel);
extern void test_bus(void);

void UartSendString(uint8 dat[], uint16 len);//20210821
extern void Uart3SendString(uint8 dat[], uint16 len);//20210821
/*!
  * @brief  初始化所有的硬件设备。配置CPU寄存器和外设的寄存器
  * @param  None
  * @retval None
  */
void BspInit(void)
{
//	  PortInit();
//    Usart3Config();
//	
//	  while(1){
//			 uint8   buff[10];
//			 buff[0]=0xf5;
//			 buff[1]=0x00;
//			
////		   Uart0SendString(buff,2);	
//			 USART_SendData(M4_USART3,buff[0]);
//			 for(int k=0;k<100000;k++);
//			
//		}
	  AdcConfig();  
    PortInit();

	
  //  AdcInit();

//	    M4_PORT->PCRC14_f.DDIS = 0;
//    M4_PORT->PCRC14_f.PUU = Enable; ///< 上拉使能 <PC14>
//    M4_PORT->PCRC14_f.POUTE = 0x1;  ///< 输出允许

//配置四个回路的输出定时器
			TimeraUnitConfig(0,Int015_IRQn);
			TimeraUnitConfig(1,Int016_IRQn);
			TimeraUnitConfig(2,Int017_IRQn);
			TimeraUnitConfig(3,Int018_IRQn);
			
     //同步时钟，1毫秒1次
      Timer02Config();

	  //配置8个回路的时钟，timer61四个回路，timer62四个回路，每个分别一个中断，加快速度
	  //CompareConfigTimer6();

	  //配置串口

#if BOARD_2024	
	    Usart3Config();
#else
	    UsartConfig();
			RS485_DE_RECEIVE();
#endif

//    TimeraUnit2Config();
//    TimeraUnit3Config();    //20微秒
//    TimeraUnit4Config();    //20微秒

//while(1)
//{
//    uint16_t verify;
//    uint8 buff[50];
//    buff[0] = 0xf5;
//    buff[1] = 8;
//    buff[2] = 1;
//    buff[3] = 250;
//    buff[4] = 1;
//    buff[5] = 1;
//    verify = 1;
//    buff[6] = verify % 256;
//    buff[7] = verify / 256;
//    UartSendString(buff, 8);
//	  for(int k=0;k<1000000;k++);
//}

	  TimeraUnit5Config();  //10微秒，缓启动用
	
//100微秒，低优先级，低于AD采样，以及编码，用于监视各种状态
     TimeraUnit6Config();  	
	
//    Timer0Config();
}

/*!
  * @brief  Initialize Clock.
  * @param  None
  * @retval None
  */
void ClkInit(void)
{
     stc_clk_xtal_cfg_t   stcXtalCfg;
    stc_clk_mpll_cfg_t   stcMpllCfg;
    en_clk_sys_source_t  enSysClkSrc;
    stc_clk_sysclk_cfg_t stcSysClkCfg;

    MEM_ZERO_STRUCT(enSysClkSrc);
    MEM_ZERO_STRUCT(stcSysClkCfg);
    MEM_ZERO_STRUCT(stcXtalCfg);
    MEM_ZERO_STRUCT(stcMpllCfg);

    /* Set bus clk div. */
    stcSysClkCfg.enHclkDiv  = ClkSysclkDiv1;  /* Max 168MHz */
    stcSysClkCfg.enExclkDiv = ClkSysclkDiv2;  /* Max 84MHz */
    stcSysClkCfg.enPclk0Div = ClkSysclkDiv2;  /* Max 168MHz   100MHz*/
    stcSysClkCfg.enPclk1Div = ClkSysclkDiv4; /* Max 1MHz 20210831*/
    stcSysClkCfg.enPclk2Div = ClkSysclkDiv8;  /* Max 42MHz */
    stcSysClkCfg.enPclk3Div = ClkSysclkDiv8;  /* Max 42MHz */
	//尝试改为64，试验是否可以增加转换时间
    stcSysClkCfg.enPclk4Div = ClkSysclkDiv64;  /* Max 84MHz *///20210831
    //原来的
//	stcSysClkCfg.enPclk4Div = ClkSysclkDiv8;  /* Max 84MHz *///20210831
	
	
//    stcSysClkCfg.enHclkDiv  = ClkSysclkDiv1;  /* Max 168MHz */
//    stcSysClkCfg.enExclkDiv = ClkSysclkDiv2;  /* Max 84MHz */
//    stcSysClkCfg.enPclk0Div = ClkSysclkDiv4;  /* Max 168MHz   100MHz*/
//    stcSysClkCfg.enPclk1Div = ClkSysclkDiv2; /* Max 1MHz 20210831*/
//    stcSysClkCfg.enPclk2Div = ClkSysclkDiv4;  /* Max 42MHz */
//    stcSysClkCfg.enPclk3Div = ClkSysclkDiv4;  /* Max 42MHz */
//    stcSysClkCfg.enPclk4Div = ClkSysclkDiv2;  /* Max 84MHz *///20210831
//	
	
    CLK_SysClkConfig(&stcSysClkCfg);

    /* Switch system clock source to MPLL. */
    /* Use Xtal as MPLL source. */
    stcXtalCfg.enMode = ClkXtalModeOsc;
    stcXtalCfg.enDrv = ClkXtalHighDrv;
    stcXtalCfg.enFastStartup = Enable;
    CLK_XtalConfig(&stcXtalCfg);
    CLK_XtalCmd(Enable);

    /* MPLL config. */
//    stcMpllCfg.pllmDiv = 2;//3ul;  20230304   输入频率3分频，4MHz
//    stcMpllCfg.plln = 64;//64->32             4M*64=256M
//    stcMpllCfg.PllpDiv = 3;//2ul;             p时钟 256M/2=128M
//    stcMpllCfg.PllqDiv = 3;//2ul;             Q时钟 256/4=64M
//    stcMpllCfg.PllrDiv = 3;//2ul;             r时钟 64M

    stcMpllCfg.pllmDiv = 3;   
    stcMpllCfg.plln    = 100;
    stcMpllCfg.PllpDiv = 2;
    stcMpllCfg.PllqDiv = 5-1;
    stcMpllCfg.PllrDiv = 5-1;


//    stcMpllCfg.pllmDiv = 2;//3ul;  20230304   输入频率4分频，3MHz
//    stcMpllCfg.plln = 64;//64->32             4M*120=480M
//    stcMpllCfg.PllpDiv = 1;//2ul;             p时钟 160M
//    stcMpllCfg.PllqDiv = 3;//2ul;             Q时钟 60M
//    stcMpllCfg.PllrDiv = 3;//2ul;             r时钟 60M
    CLK_SetPllSource(ClkPllSrcXTAL);
    CLK_MpllConfig(&stcMpllCfg);

    int x;
		x=0;
		
		while(x++<20);
		
    /* flash read wait cycle setting */
    EFM_Unlock();
//    EFM_SetLatency(EFM_LATENCY_5);
    EFM_FlashCmd(Enable);
		while(EFM_GetFlagStatus(EFM_FLAG_RDY) == Reset);
    EFM_InstructionCacheCmd(Enable);

    EFM_Lock();

    /* Enable MPLL. */
    CLK_MpllCmd(Enable);

    /* Wait MPLL ready. */
    while (Set != CLK_GetFlagStatus(ClkFlagMPLLRdy))
    {
    }

    /* Switch system clock source to MPLL. */
    CLK_SetSysClkSource(CLKSysSrcMPLL);

    stc_clk_freq_t stcClkTmp;
    CLK_GetClockFreq(&stcClkTmp);
}

/*!
  * @brief 错误处理函数
  * @param file 源代码文件名称，关键字 __FILE__ 表示源代码文件名。
  * @param line 代码行号。关键字 __LINE__ 表示源代码行号
  * @retval None
  */
void ErrorHandler(char *file, uint32_t line)
{
    /*
     * 用户可以添加自己的代码报告源代码文件名和代码行号，比如将错误文件和行号打印到串口
     * printf("Wrong parameters value: file %s on line %d\r\n", file, line)
     */

    /* 这是一个死循环，断言失败时程序会在此处死机，以便于用户查错 */
    if (line == 0)
        return;

    while(1) {;}
}


/************************ (C) COPYRIGHT JYW *********END OF FILE****/
