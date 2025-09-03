/*********************************************************************
*                SEGGER MICROCONTROLLER GmbH & Co. KG                *
*        Solutions for real time microcontroller applications        *
**********************************************************************
*                                                                    *
*        (c) 2003-2012     SEGGER Microcontroller GmbH & Co KG       *
*                                                                    *
*        Internet: www.segger.com    Support:  support@segger.com    *
*                                                                    *
**********************************************************************

--------- END-OF-HEADER --------------------------------------------*/

#define MAIN_C


// Copyright (C) Securefire  2014

/*----------------Current Version info------------------------------------------------------------  
  Target :           LPC1765BD                                             
  Fosc:              12.00000Mhz
  Hardware Version£º V1.0
  Software Version:  V1.0
  Logs:
------------------------Release Notes------------------------------------------------------
  Version      When       Who     HardWare Version      Description 
                
  V1.0      2014.11.05    »ÆÁë       V1.0 
     
----------------------------------------------------------------------------- */

//20180108   V1.1 ÏÔÊ¾ÅÌ½ÓÊÕ×Ö½Ú²»¶Ô£¬³öÏÖÉÙÁËÇ°Á½¸ö×Ö½Ú£¬ËùÓĞµÄ¿ìËÙ±¨¾¯¸ÄÎªÖ±½ÓÇı¶¯£¬ÏÔÊ¾ÅÌ²»ÔÙ½ÓÊÕÊ±¼äĞÅÏ¢¡£
//20180115   V1.2  »ØÂ·°åÔö´ó¶ÌÂ·¼ì²âÓÅ»¯£¬¼õÉÙÏÔÊ¾ÅÌµÄµØÖ·ÏÂ·¢¹¦ÄÜÑ¡Ôñ£¬½ÓÊÕÊı¾İÖ»ÓĞ3¸ö×Ö½Ú
//20180207   V1.3  Ôö¼ÓµãÎ»¿ØÖÆÅĞ¶Ï£¬»ØÂ·°å·¢ËÍÏÔÊ¾ÅÌÎª4¸ö×Ö½Ú£¬º¬ÓĞÊ±¼ä£¬
//20180316   V1.4  ÊÖ¶¯Æô¶¯ºó£¬²»ÄÜÔÙÆô¶¯,ÊÖ¶¯Æô¶¯Ã»ÓĞ±ê¼Ç
//20180614   V1.5  ³öÏÖ»ØÂ·°åÍ¨Ñ¶¹ÊÕÏ£¬ĞÅÏ¢·¢´íÊ±£¬²»·µ»Ø¡£Ôö¼ÓÁËÏû»ğË¨°´Å¥µÄµãµÆ¹¦ÄÜ¡£
//20180614   V1.6  µÇÂ¼200¸ö£¬³öÏÖ²»ÍË³ö¡£Ô­ÀúÎªÔö¼ÓÁËÒ»¸ö0µÄ·µ»Ø
//20160619   V1.7  ±¨¾¯ËÙ¶ÈÂı£¬Ïû»ğË¨µãµÆ¼ÓÁËÃğµÆ
//20180720   V1.8  µçÔ´²»ÄÜÕı³£¸üĞÂ£¬·À»ğ ÃÅ²»ÄÜÕı³£¸üĞÂµÄÎÊÌâ
//20180724   V1.9  µçÔ´Í¨Ñ¶¹ÊÕÏÊ±£¬±¨Î´Öª£¬µçÔ´¸´Î»20SÒªÖØ½¨
//20180816   V2.0  ·À»ğÃÅ¿ª¹Ø²»¶Ô£¬Ôö¼Ó¹ÊÕÏÑÓÊ±¿ÉÒÔÉèÖÃ
//20180811   V2.1  ·À»ğÃÅ×óÃÅ²»ÄÜÕı³£ÏÔÊ¾¹ÊÕÏ
//20180815   V2.2  ½ÓÊÕ´æÔÚÏà»¥¸ÉÈÅ¡£Ôö¼ÓÈí¼şÂË²¨
//20180815   V2.3  »ØÂ·°åÔö¼Ó¸ßÇøµÈÏàÍ¬Çø¶¯×÷µÄ¹¦ÄÜ¡£
//20180820   V2.4  Î´±à³Ì¼ì²âÎª¹ØÊ±£¬²»ÄÜÕı³£Áª¶¯£¬ÊäÈëÄ£¿éÔö¼ÓÀàĞÍ£¬ÖĞ¼ÌÄ£¿éÔö¼ÓÀàĞÍ
//20180827   V2.5  À­¼ÓµçÑ¹µçÁ÷´«¸ĞÆ÷¹¦ÄÜ¡£
//20180828   V2.6  Ôö¼Ó»ğÔÖÏÔÊ¾ÅÌµÄ°ëÇø£¬Ç°ÇøµÈÏÔÊ¾¹¦ÄÜ£¬Ôö¼Óµ÷ÊÔ²»Æô¶¯ÅÅÑÌ·§ºÍ·ç·§¹¦ÄÜ
//20180901   V2.7  Ôö¼Ó°´·ÖÇøÆô¶¯£¬°´ÀàĞÍÆô¶¯¡£
//20180904   V2.8  Ôö¼Ó¿ç»úÁª¶¯£¬×Ô¶¨ÒåÁª¶¯²»¶ÔµÄÎÊÌâ,Ôö¼Óµç¶¯±ÕÃÅÆ÷¹¦ÄÜ¡£
//20180926   V2.9  ·À»ğÃÅË«ÃÅÆô¶¯Ôö¼ÓÁËÁ½Â·Æô¶¯
//20181106   V3.0  Ôö¼ÓÒ»¸ö»ğ¾¯ºÍÒ»¸öÏû»ğË¨¶¯×÷
//20190110   V4.4  Ôö¼Ó±àÂëÖĞ¼ÌÆ÷¹¦ÄÜÖĞ²»ÄÜÏûÊ§µÄÎÊÌâ¡£¸ĞÎÂ²»ÄÜ±¨¾¯ÎÊÌâ
//20190301   V4.5  ĞŞ¸ÄÁË×ÜÏß½ÓÊÕµÄÈí¼ş¹ıÂË£¬²ÉÓÃ¶à´Î²ÉÑù·½Ê½¡£Ö÷Òª¹ıÂË·µ»ØµÄÖĞ¼ä¸ÉÈÅ¡£Ôö¼ÓÁË¸´Î»ÈíÓ²Ñ¡Ôñ
//20190311   V4.6  Ôö¼ÓÏÔÊ¾ÅÌµÄ±¸×¢ĞÅÏ¢ÏÔÊ¾¹¦ÄÜ
//20190527   V4.6  Á½¸öºÍ²»ÄÜÕı³£Æô¶¯£¬Ôö¼ÓÒ»¸ö·À»ğ·§·´À¡Áª¶¯,Ôö¼ÓÁË±àÂëÖĞ¼ÌÆ÷µÄÈİÁ¿ÉèÖÃ¹¦ÄÜ,Ôö¼Ó·À»ğ·§³öÁª¶¯,±¨ÎÂ¶È´«¸Ğ¹ÊÕÏµÄÎÊÌâ
//20190615   V4.7  ¸´Î»Ê±£¬½Ó¿ÉÈ¼ÆøÊ±£¬»áËÀ
//20190625   V4.8  Ôö¼ÓµçÆø»ğÔÖµÄ¶àÂ·Ì½²âÆ÷µÄ¼ì²â¡£È«²¿Ö»ÄÜÏÔÊ¾Ò»Â·ĞÅÏ¢£¬ĞŞ¸ÄÁËMÏµÁĞ³¤ÏßµÄ²»ÄÜµÇÂ¼ÎÊÌâ¡20190812 //20190815 µçÆø»ğÔÖÌ½²â¹ÊÕÏ²»ÄÜ×ÔÏûÊ§£¬µçÁ÷¼ÆËã²»¶Ô£¬½ÓµÄÊıÉÙ£¬»á³öÏÖ¹ıÔØ                  
//20190918   V4.9  Ôö¼ÓµçÆø»ğÔÖ¶àÂ·×Ô¶¯¼ì²â¹¦ÄÜ£¬M44,Ôö¼ÓÒ»µã·´Âß¼­£¬Á½µã·´Âß¼­£¬Á½µã´óÇøÂß¼­
//20191125   V5.0  Ôö¼ÓÂß¼­7£¬²¢ÁĞ·ÖÇø
//20191214   V5.1  Ôö¼ÓCO±¨¾¯,Ôö¼ÓÓàÑ¹¿ØÖÆÆ÷ÔÚ»ğÔÖ±¨¾¯ ÖĞ
//20200331   V5.2  Ôö¼Ó»ØÂ·°åµçÁ÷¿ØÖÆÊ±¼ä£¬ÓÅÏÈÆô¶¯ÊäÈëÊä³öÄ£¿é
//20201210   V5.3  ĞŞ¸ÄÎ´±à³ÌµÄ¼¯ÖĞµçÔ´ÏÂµÄµÆ¾ß¶¼±¨Ó¦¼±µçÔ´Î´±à£¬
//20201218   V5.6  ĞŞ¸ÄÁËÁ½»ğ»òÒ»Ïû¸ÄÎªÁ½»ğºÍÒ»Ïû£¬ĞŞ¸ÄÁ½»ğºÍÒ»Ñ¹Á¦¸ÄÎªÒ»»ğÒ»Ñ¹Á¦¿ª¹Ø   
//20201221   V5.7  Ôö¼ÓµØÂñµÆ£¬Ë«µØÂñµÆ£¬Ôö¼Ó´«ÊäµÄÖ±½Ó¶Ô½ÓEPS£¬Ôö¼ÓEPSµÄÁ½¸öÀàĞÍ±í²é±í£¬EPS¸Ä½á¹¹Ìå
//20201229   V5.8  Ôö¼ÓbDelayµÄÇå³ı£¬½â¾ö¸´Î»ºó´æÔÚÔÚµÄÁª¶¯
//20201302   V5.9  Áª¶¯Ê±Ã»ÓĞÅĞ¶ÏµÈÓÚ0µÄÇé¿ö£¬´Ó¶ø³¬¹ı·¶Î§
//20210707   V6.0 Ôö¼ÓÁ½¸öÑÌ¸Ğ»ğ¾¯
/*-------------------------------------------------------------------------------

  File Name:      Main.c                                                 
  Author:         »ÆÁë                                                  
  Date:           2017.11.05
  Description:    »ØÂ·°å¿ØÖÆ³ÌĞò¡£                                                 
  function£º      ³õÊ¼»¯ÏµÍ³µÄÊı¾İºÍÒı½ÅÅäÖÃºó£¬Æô¶¯Ë«»ØÂ·Ïß³Ì £¬                      
  Logs£º                                                                                                                                                                                                                
----------------------------------------------------------------------------*/
#include<stdio.h>
#include"stdlib.h"
#include "LPC17xx.h"
#include "RTOS.h"
#include "TaskPrio.h"
#include "System.h"
#include "Timer.h"
#include "Bus.h"


typedef unsigned          char uint8;
typedef unsigned short    int  uint16;
typedef unsigned          int  uint32;
typedef unsigned       __int64 uint64;
typedef  signed char            int8;

//extern struct  config_stru Config;
extern void MBusResetAllSensor(uint8 channel);
#define ON              1
#define OFF     0
extern struct TimeStr Timer;
extern uint8 MBusSetOneAddress(uint8 channel,uint8 addr);

extern uint8 InitAllBusBoard(void);
extern void MBusLinkageAutoAct(union un_alarm alarm,uint8 channel,uint8 add);

extern  struct BusStr   Bus[2]; 
extern uint16 GetCRC(uint8 data[], uint16 len);
extern void SysTickInit(void);
extern void Timer0Init(void);
extern void Timer1Init(void);
extern void Timer2Init(void);
extern void Timer3Init(void);
extern void MBusLearnSelf(uint8 channel);
extern void Uart0Init(void);


//extern void ReadAllConfig(void);
extern void CalculateAverage(uint8 channel);
extern void Uart0SendString(uint8 dat[],uint8 len);
extern uint8 SecondOver(uint8 oldSecond,uint8 secondLen);
extern struct data_stru SensorAttribute[LOOP_MAX][ADDR_MAX];
extern void MBusOutput(uint8 cmd,uint8 channel);
struct sys_stru System;
//struct config_stru Config;
static OS_STACKPTR int StackBus1[1024];  /* Task stacks         */
static OS_TASK TCBBUS1;                 /* Task-control-blocks */            /* Task-control-blocks */

static OS_STACKPTR int StackBus0[1024];  /* Task stacks         */
static OS_TASK TCBBUS0;                 /* Task-control-blocks */            /* Task-control-blocks */

//static OS_STACKPTR int StackCom[512];  /* Task stacks         */
//static OS_TASK TCBCOM;                 /* Task-control-blocks */            /* Task-control-blocks */


// void CanSendString(LPC_CAN_TypeDef* CANx,uint8_t data[8])
// {
//}

extern uint8 BusCombineLogic[CMOBINE_LOGIC_MAX][32];    //20170922

uint16 const CrcTab[] =
{
   0x0000,0xc0c1,0xc181,0x0140,0xc301,0x03c0,0x0280,0xc241,
   0xc601,0x06c0,0x0780,0xc741,0x0500,0xc5c1,0xc481,0x0440,
   0xcc01,0x0cc0,0x0d80,0xcd41,0x0f00,0xcfc1,0xce81,0x0e40,
   0x0a00,0xcac1,0xcb81,0x0b40,0xc901,0x09c0,0x0880,0xc841,
   0xd801,0x18c0,0x1980,0xd941,0x1b00,0xdbc1,0xda81,0x1a40,
   0x1e00,0xdec1,0xdf81,0x1f40,0xdd01,0x1dc0,0x1c80,0xdc41,
   0x1400,0xd4c1,0xd581,0x1540,0xd701,0x17c0,0x1680,0xd641,
   0xd201,0x12c0,0x1380,0xd341,0x1100,0xd1c1,0xd081,0x1040,
   0xf001,0x30c0,0x3180,0xf141,0x3300,0xf3c1,0xf281,0x3240,
   0x3600,0xf6c1,0xf781,0x3740,0xf501,0x35c0,0x3480,0xf441,
   0x3c00,0xfcc1,0xfd81,0x3d40,0xff01,0x3fc0,0x3e80,0xfe41,
   0xfa01,0x3ac0,0x3b80,0xfb41,0x3900,0xf9c1,0xf881,0x3840,
   0x2800,0xe8c1,0xe981,0x2940,0xeb01,0x2bc0,0x2a80,0xea41,
   0xee01,0x2ec0,0x2f80,0xef41,0x2d00,0xedc1,0xec81,0x2c40,
   0xe401,0x24c0,0x2580,0xe541,0x2700,0xe7c1,0xe681,0x2640,
   0x2200,0xe2c1,0xe381,0x2340,0xe101,0x21c0,0x2080,0xe041,
   0xa001,0x60c0,0x6180,0xa141,0x6300,0xa3c1,0xa281,0x6240,
   0x6600,0xa6c1,0xa781,0x6740,0xa501,0x65c0,0x6480,0xa441,
   0x6c00,0xacc1,0xad81,0x6d40,0xaf01,0x6fc0,0x6e80,0xae41,
   0xaa01,0x6ac0,0x6b80,0xab41,0x6900,0xa9c1,0xa881,0x6840,
   0x7800,0xb8c1,0xb981,0x7940,0xbb01,0x7bc0,0x7a80,0xba41,
   0xbe01,0x7ec0,0x7f80,0xbf41,0x7d00,0xbdc1,0xbc81,0x7c40,
   0xb401,0x74c0,0x7580,0xb541,0x7700,0xb7c1,0xb681,0x7640,
   0x7200,0xb2c1,0xb381,0x7340,0xb101,0x71c0,0x7080,0xb041,
   0x5000,0x90c1,0x9181,0x5140,0x9301,0x53c0,0x5280,0x9241,
   0x9601,0x56c0,0x5780,0x9741,0x5500,0x95c1,0x9481,0x5440,
   0x9c01,0x5cc0,0x5d80,0x9d41,0x5f00,0x9fc1,0x9e81,0x5e40,
   0x5a00,0x9ac1,0x9b81,0x5b40,0x9901,0x59c0,0x5880,0x9841,
   0x8801,0x48c0,0x4980,0x8941,0x4b00,0x8bc1,0x8a81,0x4a40,
   0x4e00,0x8ec1,0x8f81,0x4f40,0x8d01,0x4dc0,0x4c80,0x8c41,
   0x4400,0x84c1,0x8581,0x4540,0x8701,0x47c0,0x4680,0x8641,
   0x8201,0x42c0,0x4380,0x8341,0x4100,0x81c1,0x8081,0x4040,
};



uint16 GetCRC(uint8 data[], uint16 len)
{
    uint16 i;
    uint16 verify = 0xffff;
    for (i = 0; i < len; i++)
    {
        verify = (uint16)((verify >> 8) ^ CrcTab[(verify ^ data[i]) & 0xff]);
    }
    return verify;
}
void SystemDataInit(void)
{
    memset(&System,0,sizeof(System));
    
}
	
void BusDataInit(void)
{
    memset(&Bus[0],0,sizeof(struct BusStr));
    memset(&Bus[1],0,sizeof(struct BusStr));
    
}
	

struct TimeStr Timer;

// ********************************************************************
// *  º¯ÊıÃû£º      RitInit
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ×ÜÏßÍ¨Ñ¶¹¦ÄÜ
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ÊäÈë²ÎÊıÀàĞÍ£ºÎŞ
// *  Êä³ö²ÎÊıÀàĞÍ£ºÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
void SysTickInit(void)
{
//	SysTick_Config(0xea60);
    SysTick_Config(0x17700);
}

// ********************************************************************
// *  º¯ÊıÃû£º      Timer0Init
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ18ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ×ÜÏßÍ¨Ñ¶¹¦ÄÜ
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ18ÈÕ
// *  ÊäÈë²ÎÊıÀàĞÍ£ºÎŞ
// *  Êä³ö²ÎÊıÀàĞÍ£ºÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
 void Timer0Init(void)
{
  //  LPC_SC->PCONP |= (1 << 9);                //´ò¿ª¶¨Ê±Æ÷Ä£¿é
    LPC_TIM0->CTCR    = 0;                             //¶¨Ê±Æ÷Ä£Ê½
    LPC_TIM0->IR      = 1;                             //ÖĞ¶Ï±êÖ¾
    LPC_TIM0->TC      = 0;                             //Çå0¶¨Ê±Æ÷
    LPC_TIM0->PR      =  23;                          //ÉèÖÃ·ÖÆµÏµÊı 24
   // LPC_TIM0->MCR     = 1;                             //ÉèÖÃMR0Æ¥ÅäºóTC²¢²úÉúÖĞ¶Ï
    //LPC_TIM0->MR0     = 5500;          //ÉèÖÃÖĞ¶ÏÊ±¼ä
    LPC_TIM0->TCR     = 0x01;                          //Æô¶¯¶¨Ê±Æ÷
    NVIC_EnableIRQ(TIMER0_IRQn);                      //ÉèÖÃÖĞ¶Ï²¢Ê¹ÄÜ
//    NVIC_SetPriority(TIMER0_IRQn, 17);  //
    NVIC_SetPriority(TIMER0_IRQn, 19);  //20190404
}
//// ********************************************************************
//// *  º¯ÊıÃû£º      Timer1Init
//// *  ´´½¨ÈÕÆÚ£º    2015Äê06ÔÂ24ÈÕ
//// *  ´´½¨ÈË£º      »ÆÁë
//// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯T1¶¨Ê±Æ÷ÖĞ¶Ï³ÌĞò,¶¨Ê±1MS£¬ÏµÍ³¼ÆÊ±
//// *  ĞŞ¸ÄÈÕÆÚ£º    2015Äê06ÔÂ24ÈÕ
//// *  ÊäÈë²ÎÊı£ºÎŞ
//// *  Êä³ö²ÎÊı£ºÎŞ
//// *  ·µ»ØĞÅÏ¢£º    ÎŞ
//// ********************************************************************
void Timer1Init (void)
{
    LPC_SC->PCONP |= (1 << 9);                         //´ò¿ª¶¨Ê±Æ÷Ä£¿é
    LPC_SC->PCONP |= (1 << 1);                         //´ò¿ª¶¨Ê±Æ÷Ä£¿é
    LPC_TIM1->CTCR    = 0;                             //¶¨Ê±Æ÷Ä£Ê½
    LPC_TIM1->TC      = 0;                             //Çå0¶¨Ê±Æ÷
    LPC_TIM1->IR      = 1;                             //ÖĞ¶Ï±êÖ¾
    LPC_TIM1->PR      = 23;                            //ÉèÖÃ·ÖÆµÏµÊı24
    LPC_TIM1->MCR     = 3;                             //ÉèÖÃMR0Æ¥Åäºó¸´Î»TC²¢²úÉúÖĞ¶Ï
    LPC_TIM1->MR0     = 20;//500;                           //ÉèÖÃÖĞ¶ÏÊ±¼ä 20usÖĞ¶ÏÒ»´Î
    NVIC_SetPriority(TIMER1_IRQn, 17);//19->17
    NVIC_EnableIRQ(TIMER1_IRQn);                       //ÉèÖÃÖĞ¶Ï²¢Ê¹ÄÜ
    LPC_TIM1->TCR     = 0;//0x01;                          //Æô¶¯¶¨Ê±Æ÷

}

//// ********************************************************************
//// *  º¯ÊıÃû£º      Timer2Init
//// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ13ÈÕ
//// *  ´´½¨ÈË£º      »ÆÁë
//// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯T2¶¨Ê±Æ÷£¬ÓÃÓÚ·¢Éù
//// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ13ÈÕ
//// *  ÊäÈë²ÎÊıÀàĞÍ£ºÎŞ
//// *  Êä³ö²ÎÊıÀàĞÍ£ºÎŞ
//// *  ·µ»ØĞÅÏ¢£º    ÎŞ
//// ********************************************************************
void Timer2Init (void)
{
    LPC_SC->PCONP |= (1 << 9);                //´ò¿ª¶¨Ê±Æ÷Ä£¿é
    LPC_SC->PCONP |= (1 << 22);                           //´ò¿ª¶¨Ê±Æ÷3
    LPC_TIM2->CTCR    = 0;                             //¶¨Ê±Æ÷Ä£Ê½
    LPC_TIM2->TC      = 0;                             //Çå0¶¨Ê±Æ÷
    LPC_TIM2->IR      = 1;                             //ÖĞ¶Ï±êÖ¾
    LPC_TIM2->PR      = 23;                            //ÉèÖÃ·ÖÆµÏµÊı24
    LPC_TIM2->MCR     = 3;                             //ÉèÖÃMR0Æ¥Åäºó¸´Î»TC²¢²úÉúÖĞ¶Ï
    LPC_TIM2->MR0     = 20;//500;                          //ÉèÖÃÖĞ¶ÏÊ±¼ä 20usÖĞ¶ÏÒ»´Î
    NVIC_SetPriority(TIMER2_IRQn, 18);
    NVIC_EnableIRQ(TIMER2_IRQn);                       //ÉèÖÃÖĞ¶Ï²¢Ê¹ÄÜ
    LPC_TIM2->TCR     = 0;//0x01;                          //Æô¶¯¶¨Ê±Æ÷

}

//// ********************************************************************
//// *  º¯ÊıÃû£º      Timer3Init
//// *  ´´½¨ÈÕÆÚ£º    2011Äê06ÔÂ24ÈÕ
//// *  ´´½¨ÈË£º      »ÆÁë
//// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯T3¶¨Ê±Æ÷£¬ÓÃÓÚ°´¼üºÍµÆÉ¨Ãè,¶¨Ê±15MS
//// *  ĞŞ¸ÄÈÕÆÚ£º    2011Äê06ÔÂ24ÈÕ
//// *  ÊäÈë²ÎÊı£ºÎŞ
//// *  Êä³ö²ÎÊı£ºÎŞ
//// *  ·µ»ØĞÅÏ¢£º    ÎŞ
//// ********************************************************************
//void Timer3Init (void)
//{
//    LPC_SC->PCONP |= (1 << 9);                         //´ò¿ª¶¨Ê±Æ÷Ä£¿é
//	LPC_SC->PCONP |= (1 << 23);                           //´ò¿ª¶¨Ê±Æ÷3
//    LPC_TIM3->IR      = 1;                             //ÖĞ¶Ï±êÖ¾
//    LPC_TIM3->PR      = 14;                          //ÉèÖÃ·ÖÆµÏµÊı 15
//    LPC_TIM3->MCR     = 3;                             //ÉèÖÃMR0Æ¥Åäºó¸´Î»TC²¢²úÉúÖĞ¶Ï
//    LPC_TIM3->MR0     = 5000;                       //ÉèÖÃÖĞ¶ÏÊ±¼ä1.8ms
//    
//    NVIC_EnableIRQ(TIMER3_IRQn);                       //ÉèÖÃÖĞ¶Ï²¢Ê¹ÄÜ                       //Æô¶¯¶¨Ê±Æ÷
//    NVIC_SetPriority(TIMER3_IRQn, 22);
//    LPC_TIM3->TCR     = 0x01;   
//}
void Uart0Init(void)
{
    uint16 usFdiv;
    LPC_UART0->LCR = 0x83;             //ÔÊĞíÉèÖÃ²¨ÌØÂÊ
//    LPC_UART0->LCR = 0xab;               //8bit
    usFdiv = 13;//80;//24000000/16/115200;       // ÉèÖÃ²¨ÌØÂÊ    £¬1500000Îª·ÖÆµºóµÄÍâ²¿ÉèÖÃ×ÜÏßËÙ¶È
    LPC_UART0->DLM = usFdiv/256;
    LPC_UART0->DLL = usFdiv%256;
    LPC_UART0->LCR = 0x23;//0x2b; ÎŞĞ£Ñé
    LPC_UART0->FCR = 0x0f;               //Ê¹ÓÃfifo,14×Ö½ÚÖĞ¶Ï                                       //ÁîDIVADDVAL=0    2/9 *80 = 97.7                               
    LPC_UART0->FDR   =  0xf0;                                           // MULVAL²»¿ÉÎª0                
    NVIC_EnableIRQ(UART0_IRQn);        // Ê¹ÄÜUARTÖĞ¶Ï
    NVIC_SetPriority(UART0_IRQn, 25);   // ²¢ÅäÖÃÓÅÏÈ¼¶   
    LPC_UART0->IER  = 0x01;            //Ê¹ÄÜ½ÓÊÕÖĞ¶Ï 
}

  
 

//  ;
//  LPC_ADC->ADDR1;
//  LPC_ADC->ADDR2;

//  LPC_ADC->ADSTAT;
//  LPC_ADC->ADTRM;
void AdcInit(void)
{
	uint8_t div;
	uint32_t cr = 0;
	uint32_t clk;
    LPC_SC->PCONP |= (1 << 12);                //´ò¿ªADC power
//	LPC_ADC->ADTRM = 0xF00;
	LPC_ADC->ADINTEN = 0;		/* Disable all interrupts */
//    LPC_ADC->ADCR = 0x00201e03;    
    LPC_ADC->ADCR = 0x00200103;  
//    NVIC_EnableIRQ(ADC_IRQn);        // Ê¹ÄÜUARTÖĞ¶Ï
//    NVIC_SetPriority(ADC_IRQn, 26);   // ²¢ÅäÖÃÓÅÏÈ¼¶   
//  LPC_ADC->ADGDR;

}



void HardFault_Handler(void)
{
    NVIC_SystemReset();
}




void UART0_IRQHandler (void)
{
    uint16 i;
    uint8 dat;
	OS_EnterNestableInterrupt();
    i = LPC_UART0->IIR & 0x0E;
    if(i == 0x04)     //½ÓÊÕÖĞ¶Ï
    { 
        dat = LPC_UART0->RBR;
        switch (System.BusRecCnt)
        {			
            case 0:
                if (0xf5 == dat)
                {
                    System.BusRecBuff[System.BusRecCnt++] = dat;
                }
//                else
//                {
//                    System.BusRecBuff[System.BusRecCnt] = dat;
//                }
                break;
            case 1:
                if (dat >= 6 && dat <= 50)
                {
                    System.BusRecBuff[System.BusRecCnt++] = dat;
                }
                else if (0xf5 == dat)
                {
                    System.BusRecBuff[0] = 0xf5;
                    System.BusRecCnt = 1; 
                }
                else
                {
                    System.BusRecCnt = 0;
                }
                break;
            default :
                System.BusRecBuff[System.BusRecCnt++] = dat; 
                if (System.BusRecCnt >= System.BusRecBuff[1])
                {
                    System.BusRecCnt = 0;
                    OS_EVENT_Set(&System.EventSerialRecOk);
                }            
                if(System.BusRecCnt >= 50)
                {
                    System.BusRecCnt = 0;
                }
                break;   
            }                
    }
    else if(i == 0x0c)     //³¬Ê±ÖĞ¶Ï
    {
        System.BusRecCnt = 0; 
        OS_EVENT_Set(&System.EventSerialRecOk);
    }
    OS_LeaveNestableInterrupt(); 	
}
	


// ********************************************************************
// *  º¯ÊıÃû£º      PinInit
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯Íâ²¿Òı½Å
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ÊäÈë²ÎÊı£º    ÎŞ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
void PinInit(void)
{
	LPC_PINCON->PINSEL0 = 0x405c005f;  //   P00/01 sda/scl p02/03 txdrxd p10/11txdrxd  p15 txd  09 mat
//   	LPC_PINCON->PINSEL1 = 0x15403c01;  //p016 txd p21/22 rd td p027 /28 sda scl p029/030 usb+/- 
   	LPC_PINCON->PINSEL1 = 0x15417c01;  //p016 txd p21/22 rd td 23 ad0 24ad1 p027 /28 sda scl p029/030 usb+/- 	
	LPC_PINCON->PINSEL2 = 0x0;        //p10-15È«ÎªIO¿Ú
//	LPC_PINCON->PINSEL3 = 0x0ff00000; //26 27 28 29 ·Ö±ğÎªCAP1,CAP2,MAT mat   	
    LPC_PINCON->PINSEL3 = 0x0f000000; //28 29 ·Ö±ğÎª,MAT mat 
	LPC_PINCON->PINSEL4 = 0x00500000; //P2 eint1,eint0 ÆäËüµÄÈ«ÎªIO¿Ú
//	LPC_PINCON->PINSEL4 = 0x00000000; //P2 eint1 ÆäËüµÄÈ«ÎªIO¿Ú
//	LPC_PINCON->PINSEL5 = 0x0;
//	LPC_PINCON->PINSEL6 = 0x0;
	LPC_PINCON->PINSEL7 = 0x0;
//	LPC_PINCON->PINSEL8 = 0x0;
	LPC_PINCON->PINSEL9 = 0x0f000000;//  428/429 txdrxd
	LPC_PINCON->PINSEL10 = 0x0;
//	LPC_PINCON->PINMODE0 = 0;
	LPC_PINCON->PINMODE1 = 0x0002800;
//	LPC_PINCON->PINMODE2 = 0;
	LPC_PINCON->PINMODE3 =  0x00a00000;   //cap pulldown
//	LPC_PINCON->PINMODE4 = 0;//0x000000f0;
//	LPC_PINCON->PINMODE5 = 0;
//    LPC_PINCON->PINMODE6 = 0;
	LPC_PINCON->PINMODE7 = 0xffffff00;
//	LPC_PINCON->PINMODE8 = 0;
//	LPC_PINCON->PINMODE9 = 0;
	        
    LPC_GPIO0->FIODIR0 = 0x3f;   //
	LPC_GPIO0->FIODIR1 = 0xff;
	LPC_GPIO0->FIODIR2 = 0x7f;  //2017
	LPC_GPIO0->FIODIR3 = 0xfe;   //2017
    LPC_GPIO1->FIODIR0 = 0xff;
	LPC_GPIO1->FIODIR1 = 0xff;
	LPC_GPIO1->FIODIR2 = 0xff;
	LPC_GPIO1->FIODIR3 = 0xf3;
	LPC_GPIO2->FIODIR0 = 0;
	LPC_GPIO2->FIODIR1 = 0xf3;
	LPC_GPIO2->FIODIR2 = 0xff;     //0xbf;
 	LPC_GPIO2->FIODIR3 = 0xff; 
    LPC_GPIO3->FIODIR3 = 0;    
	LPC_GPIO4->FIODIR3 = 0xff;     //14 out
//    LPC_GPIO4->FIOSET3 = 0xff;//  0x20;

}
// ********************************************************************
// *  º¯ÊıÃû£º      ClkInit
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯Ê±ÖÓ
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ÊäÈë²ÎÊı£º    ÎŞ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
uint8 ClkInit(void)
{	 
    uint16 i;
    uint8 status; 
     LPC_SC->SCS = 0x20;          //Íâ²¿Ê±ÖÓ,12M
     for(i = 0;i < 200;i++)
     {
        __NOP();
        __NOP();
        if( LPC_SC->SCS & 0x40)
        {
            break;
        }
     }
     if( LPC_SC->SCS&0x40)    
     {
        LPC_SC->SCS = 0x20;          //Íâ²¿Ê±ÖÓ,12M 
        status = 1;
     }
     else
     { // LPC_SC->SCS = 0x20;          //Íâ²¿Ê±ÖÓ,12M 
        status = 0;
        return 0;
     }
//	 LPC_SC->EXTMODE = 0x02;           //ÑØ´¥·¢
//	 LPC_SC->EXTPOLAR = 0x02;
	 LPC_SC->CLKSRCSEL = 0x01;         //Ñ¡ÔñÖ÷Ê±ÖÓÎªPLL0Ê±ÖÓÔ´
	 LPC_SC->PLL0CFG = 0x13;           //N = 1,M = 20,   480M
	 LPC_SC->CCLKCFG = 0x04;           //5·ÖÆµ£¬ÏµÍ³Ê±ÖÓ96M
	 LPC_SC->USBCLKCFG = 0x09;         //10·ÖÆµ£¬48M
	 LPC_SC->PCLKSEL0 = 0x00;          //ËùÓĞÍâÉèÈ«²¿4·ÖÆµÖ÷Æµ 
	 LPC_SC->PCLKSEL1 = 0x00;          //ËùÓĞÍâÉèÈ«²¿4·ÖÆµÖ÷Æµ      
     LPC_SC->PLL0CON   = 0x01;             // PLL0 Enable                        
     LPC_SC->PLL0FEED  = 0xAA;
     LPC_SC->PLL0FEED  = 0x55;
     while (!(LPC_SC->PLL0STAT & (1<<26)));// Wait for PLOCK0                   
     LPC_SC->PLL0CON = 0x03;           //ÉèÖÃPPL0Ê¼ÄÜ    
     LPC_SC->PLL0FEED = 0xaa;
     LPC_SC->PLL0FEED = 0x55;
     return status;
      //ppl1
      
//     LPC_SC->EXTMODE = 0x02;      //ÑØ´¥·¢
//	 LPC_SC->EXTPOLAR = 0x02;
//     LPC_SC->PLL0CON = 0x03;           //ÉèÖÃPPL1Ê¼ÄÜ
//	 LPC_SC->CLKSRCSEL = 0x01;    //Ñ¡ÔñÖ÷Ê±ÖÓÎªPLL0Ê±ÖÓÔ´
//	 LPC_SC->PLL0CFG = 0x13;      //N = 1,M = 20,   432M
//	 LPC_SC->CCLKCFG = 0x07;      //8·ÖÆµ£¬ÏµÍ³Ê±ÖÓ60M
//	 LPC_SC->USBCLKCFG = 0x09;    //10·ÖÆµ£¬48M
//	 LPC_SC->PCLKSEL0 = 0;
//	 LPC_SC->PCLKSEL1 = 0;        //ËùÓĞÍâÉèÈ«²¿4·ÖÆµÖ÷Æµ   
}



void ExtInit(void)
{
    LPC_SC->EXTMODE = 0x03;      //ÑØ´¥·¢
    LPC_SC->EXTPOLAR = 0x00;
    NVIC_SetPriority(EINT0_IRQn, 23);
    NVIC_EnableIRQ(EINT0_IRQn);
    NVIC_SetPriority(EINT1_IRQn, 24);
    NVIC_EnableIRQ(EINT1_IRQn);     
}
 // ********************************************************************
// *  º¯ÊıÃû£º      InitWatchDog
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯¿´ÃÅ¹·
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ05ÈÕ
// *  ÊäÈë²ÎÊı£º    ÎŞ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
void InitWatchDog(void)
{
    LPC_WDT->WDCLKSEL = 0;
    LPC_WDT->WDTC = 2000000;  //2s,4MµÄÊ±ÖÓ    ,Ò»¸öÖÜÆÚ1US
    LPC_WDT->WDMOD = 0x03;    // Ê¹ÄÜWDT ,Òç³ö¸´Î»                           
    LPC_WDT->WDFEED = 0xAA;                        
    LPC_WDT->WDFEED = 0x55; 
    
   NVIC_DisableIRQ(WDT_IRQn);       
}
  // ********************************************************************
// *  º¯ÊıÃû£º      InitHardware
// *  ´´½¨ÈÕÆÚ£º    2014Äê10ÔÂ05ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ³õÊ¼»¯ÏµÍ³
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê10ÔÂ05ÈÕ
// *  ÊäÈë²ÎÊı£º    ÎŞ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
void InitHardware(void)
{
    PinInit();     
    SystemDataInit(); 
    if(ClkInit())         //ÏµÍ³Ê±ÖÓ³õÊ¼»¯³É¹¦
    {

    }
    else
    {
        while(1);
    }
	SysTickInit();
	Uart0Init();  
    Timer0Init(); 
	Timer1Init(); 
    Timer2Init();
//    Timer3Init();
//	ReadAllConfig();
	ExtInit();
    AdcInit();
	
}
//void ResetAlarm(void)
//{
//	uint16 i;
//	
//	for(i = 0;i<ADDR_MAX;i++)
//	{
//		if(SensorAttribute[0][i].SensorType == SCI51 || SensorAttribute[0][i].SensorType == SCI50)
//		{
//			if(SensorAttribute[0][i].Sensor.Module.bOutAct)
//			{
//				NeatenAlarmInfo(SensorAttribute[0][i].Block,i+1,ALARM_ACT,TYPE_SOUND_LIGHT,REDUCE); 
//			    SensorAttribute[0][i].Sensor.Module.bOutAct = 0;
//			}
//		}
//	}
//	BusInit(0);
//	BusInit(1);
//	BusOutput(LOW,0);
//    BusOutput(LOW,1);	
////	IsolateInit();
////	System.AlarmFaultTotal = 0;
////	System.FireTotal = 0;
////	System.IsolateTotal = 0;
//	SystemDataInit();

//	OS_Delay(500);	
//}
void FeedWatchDog(void)
{
    LPC_WDT->WDFEED  = 0xAA;  //
    LPC_WDT->WDFEED  = 0x55;  //
}



extern void MBusCommunionCommand(uint8 addr,uint8 buff[],uint8 cmd,uint8 channel);
extern uint8 MBusQueryValue(uint8 channel,uint8 addr);

void MBusMuteAllSensor(uint8 channel)
{
	uint8 i;
    uint8 buff[8];
	if(channel > 1)
	{
		channel = 1;
	}
	for(i = 0;i < 3;i++)
    {
		MBusCommunionCommand(0,buff,CMD_BUSM_MUTE,channel);
		OS_Delay(6);
    }
	

}


uint16 GetAdcValue(uint8 channel)
{
    uint16 value;
    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
    if(channel)
    {
        
        LPC_ADC->ADCR &= 0xfffff00;
        LPC_ADC->ADCR |= 0x02;
        LPC_ADC->ADCR |= 1 << 24;
        while((LPC_ADC->ADSTAT&0x02) == 0)
        {
            if(LPC_ADC->ADSTAT&0x0200)
            {
                OS_LeaveNestableInterrupt();
                return 0;
            }
        }
        value = (uint16)LPC_ADC->ADDR1;
        value >>= 4;
    }
    else
    {
        LPC_ADC->ADCR &= 0xfffff00;
        LPC_ADC->ADCR |= 0x01;
        LPC_ADC->ADCR |= 1 << 24;
        while((LPC_ADC->ADSTAT&0x01) == 0)
        {
            if(LPC_ADC->ADSTAT&0x0100)
            {
                OS_LeaveNestableInterrupt();
                return 0;
            }
        }
        value = (uint16)LPC_ADC->ADDR0;
        value >>= 4;
    }
    LPC_ADC->ADCR &= ~(1 << 24);  
    OS_LeaveNestableInterrupt();
    return value;
}

uint16 GetCurrent(uint8 channel)
{
    uint16 i;
    uint32_t current = 0;
//    for(i = 0;i <= 1;i++)
//    {
//        current += GetAdcValue(channel);
//    }
//    current /= 2;
    
    current = GetAdcValue(channel);
    current = (current *8)/10;
    if(current > 330)
    {
        current -= 330;
        return (current * 38/10);
    }
    else
    {
        return 0;
    }
    
}
extern uint8 MBusControlUnit(uint8 channel,uint8 addr,uint8 dat[2]);//20201217 add linkage net
extern uint8 MBusSetSensorProg(uint8 addr ,uint8 sta[],uint8 channel);
extern void MBusOutEnable(uint8 on_off,uint8 channel);
extern void CheckBusShort(uint8 channel);
extern uint8 MBusQuerySensorHistory(uint8 channel,uint8 addr,uint8 sta[]);//20201031
extern void SendBusCmd(uint8 cmd,uint8 dat[],uint8 len);
// ********************************************************************
// *  º¯ÊıÃû£º      main
// *  ´´½¨ÈÕÆÚ£º    2014Äê11ÔÂ06ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ³ÌĞòÈë¿Ú
// *  ĞŞ¸ÄÈÕÆÚ£º    2014Äê11ÔÂ06ÈÕ
// *  ÊäÈë²ÎÊı£º    ÎŞ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
//extern void LinkageAutoAct(union un_alarm alarm,uint8 channel,uint8 add);

//extern uint8 ManageBusShort(uint8 channel);
//extern void BusShortCheckEnable(uint8 on_off,uint8 channel);
void MBusInterval(uint8 channel,uint8 onOff);
void FaultRedisplay(uint8 channel);
void BusTask(uint8 channel)
{  
    
//	uint16 cnt;
//	uint8 addr;
    uint8 i;
    uint8 buff[10];
    uint8 intervalCount;
    union un_alarm alarm;
	if(channel > 1)
	{
		channel = 1;
	}
    OS_EVENT_Create(&Bus[channel].EventSendOk);
	OS_EVENT_Create(&Bus[channel].EventReceiveOk);
    OS_EVENT_Create(&Bus[channel].EventIdle);
	Bus[channel].Cmd = CMD_BUS_PATROL; 
    MBusOutEnable(ON,channel);
    MBusOutput(LOW,channel);    
    while(0 == System.bConfigOk)
    {
        if(Bus[channel].Cmd == CMD_BUS_RESET)
        {
            NVIC_SystemReset();
            break;
        }
        OS_Delay(50);
    }
    MBusInit(channel);
    OS_Delay(500);
//    
//    Bus[channel].LoopShort = 1;  //20200907 add
    MBusOutput(HIGH,channel);
    for(i = 0; i < 20;i++)
    {
        OS_Delay(10);
        CheckBusShort(channel);
        
    }
    Bus[channel].InitOver = 0x55;
//    while(1)
//    {
//        OS_Delay(10);
//        MBusCommunionCommand(1,buff,CMD_BUSM_PATROL,channel);
//    }
	while(1)
	{
        OS_EVENT_Set(&Bus[channel].EventIdle);    
	    OS_Delay(8);
//        if(Bus[channel].IsShort)
//        {
//            if(Bus[channel].LoopShort)
//            {
//                Bus[channel].IsShort = 0;
//                Bus[channel].OverLoad = 0;
//                MBusOutEnable(ON,channel);
//                MBusOutput(LOW,channel);
//                OS_Delay(1000);
//                MBusOutEnable(ON,channel);
//                MBusOutput(HIGH,channel);
//                OS_Delay(2);
//                continue;
//            }
//            else
//            {                
//                Bus[channel].Current = GetCurrent(channel);
//                if(Bus[channel].Current > 1500)
//                {
//                    if(Bus[channel].LoopShort == 0)
//                    {
//                        Bus[channel].LoopShort = 1;
//                        NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_SHORT,TYPE_BUS,1); 
//                    }
//                }
//                else
//                {
//                    Bus[channel].IsShort = 0;
//                    if(Bus[channel].LoopShort)
//                    {
//                        Bus[channel].LoopShort = 0;
//                        NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_SHORT,TYPE_BUS,0); 
//                    }
//                }
//            }
//        }
//        else
//        {
//            if(Bus[channel].LoopShort)
//            {
//                Bus[channel].LoopShort = 0;
//                NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_SHORT,TYPE_BUS,0); 
//            }
//            if(Bus[channel].LoopErrCnt > 251)
//            { 
//                Bus[channel].Current = GetCurrent(channel);
//                if(Bus[channel].Current > 380)
//                {
//                    if(Bus[channel].OverLoadCnt++ >= 10)
//                    {  
//                        if(Bus[channel].LoopFault == 0)
//                        {
//                            Bus[channel].LoopFault = 1;
//                            NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_OVER_LOADING,TYPE_BUS,1); 
//                        }
//                        Bus[channel].OverLoadCnt = 11;                
//                        MBusOutEnable(ON,channel);
//                        MBusOutput(LOW,channel);
//                        OS_Delay(500);
//                        MBusOutEnable(ON,channel);
//                        MBusOutput(HIGH,channel);
//                        OS_Delay(50);
//                        continue;
//                    }                        
//                }
//                else
//                {
//                    Bus[channel].OverLoadCnt = 0;
//                    if(Bus[channel].LoopFault)
//                    {
//                        Bus[channel].LoopFault = 0;
//                        NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_OVER_LOADING,TYPE_BUS,0); 
//                    }
//                }
//                
//            }
//            else
//            {
//                if(Bus[channel].LoopFault)
//                {
//                    Bus[channel].LoopFault = 0;
//                    Bus[channel].OverLoadCnt = 0;
//                    NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,ALARM_FAULT,TYPE_BUS,0); 
//                }
//            }
//        }
        OS_EVENT_Reset(&Bus[channel].EventIdle);
		switch(Bus[channel].Cmd)
		{
			case CMD_BUS_PATROL:
				MBusBusPatrol(channel);   //×ÜÏßÑ²¼ì
				break;
			case CMD_BUS_SET_LED:
				if(MBusSetSensorLed(Bus[channel].LedAddr,Bus[channel].LedData,channel))
				{
                    SendAnswer(1,CMD_BUS_SET_LED);
				}
				else
				{
                    SendAnswer(0,CMD_BUS_SET_LED);
				}
				Bus[channel].Cmd = CMD_BUS_PATROL;
				break;
           	case CMD_BUS_SET_PROG:  //20201031
				if(MBusSetSensorProg(Bus[channel].SpyAddr,Bus[channel].SpyBuff,channel))
				{
                    SendAnswer(1,CMD_BUS_SET_PROG);
				}
				else
				{
                    SendAnswer(0,CMD_BUS_SET_PROG);
				}
				Bus[channel].Cmd = CMD_BUS_PATROL;
				break;
			case CMD_BUS_QUERY_HISTORY:
				if(MBusQuerySensorHistory(channel,Bus[channel].SpyAddr,Bus[channel].SpyBuff))
				{					
					for(i = 0;i < 4;i++)
					{	
						buff[i] = Bus[channel].ReceiveBuff[i];				
					}
					SendBusCmd(CMD_BUS_QUERY_HISTORY,buff,4);
				}
				else
				{
                    SendAnswer(0,CMD_BUS_QUERY_HISTORY);
				}
				Bus[channel].Cmd = CMD_BUS_PATROL;
				break;
			case CMD_BUS_ASK_VALUE:
				MBusQueryValue(channel,Bus[channel].SpyAddr);
				Bus[channel].Cmd = CMD_BUS_PATROL;
				break;
			case CMD_BUS_LOGIN:
                Bus[channel].Login = 1;
				MBusRecordBusDevice(channel);
				Bus[channel].Login = 0;
				Bus[channel].Cmd = CMD_BUS_PATROL ;
				break;
			case CMD_BUS_SET_ADDR:
				if(MBusSetOneAddress(channel,Bus[channel].SpyAddr) == OK)
				{
                    SendAnswer(1,CMD_BUS_SET_ADDR);
				}
				else
				{           
                    SendAnswer(0,CMD_BUS_SET_ADDR);
				}	
				Bus[channel].Cmd = CMD_BUS_PATROL ;			
				break;
           	case CMD_BUS_ACT_ADDR:
                    
                if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].Isolate == TRAIT_ISOLATE)
			    {
				    SendAnswer(RESULT_ISOLATE,CMD_BUS_ACT_ADDR);
			    }
                else if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].bFault)
                {
                    SendAnswer(0,CMD_BUS_ACT_ADDR);
                }
                else
                {
                    if((SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OUTPUT) 
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
					|| (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INOUTPUT) 
					|| (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SOUND_LIGHT) 
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OPEN)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_BI_OPEN)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_DIRECT_MODULE)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SHUT)                     
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT_D)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_FLOODLIGHT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR_D)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_EPS))
                    {
                        if(MBusControlModuleByAddress(channel,Bus[channel].ActAddr,Bus[channel].ActData) == OK)
                        {
                            SendAnswer(1,CMD_BUS_ACT_ADDR);
                            if(Bus[channel].ActData) 
                            {
                                if(SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType == TYPE_BI_OPEN)
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
                                    NeatenAlarmInfo(channel|(1<<5),Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
                                }
                                else if((SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType <= TYPE_INDICATOR_FLOOR_D))
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_EMERGENCY,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
                                }
                                else
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1); 
                                }
                            }
                            else
                            {
                                if(SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType == TYPE_BI_OPEN)
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0);
                                    NeatenAlarmInfo(channel|(1<<5),Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0);
                                }
//                                else if(SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType == TYPE_EPS)
                                else if((SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType <= TYPE_INDICATOR_FLOOR_D))
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_EMERGENCY,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0);
                                }
                                else
                                {
                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0); 
                                }
                            }
                            if(SensorAttribute[channel][Bus[channel].ActAddr - 1].bDelay)
                            {   
                                SensorAttribute[channel][Bus[channel].ActAddr - 1].bDelay = 0;
                                NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,ALARM_DELAY,SensorAttribute[channel][Bus[channel].ActAddr-1].SensorType,0);
                            }
                        }
                        else
                        {           
                            SendAnswer(0,CMD_BUS_ACT_ADDR);
                        }
                    }
                    else  
                    {
                       SendAnswer(RESULT_TYPE_ERR,CMD_BUS_ACT_ADDR); 
                    }
                }                    
				Bus[channel].Cmd = CMD_BUS_PATROL ;			
				break;
                         	
         case CMD_BUS_LINKAGE://20201218 add
                    
                if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].Isolate == TRAIT_ISOLATE)
			    {
				    SendAnswer(RESULT_ISOLATE,CMD_BUS_ACT_ADDR);
			    }
                else if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].bFault)
                {
                    SendAnswer(0,CMD_BUS_ACT_ADDR);
                }
                else
                {
                    if((SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_CONTROLLER) 
                    || (SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
                    || (SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_EPS))
                    {
                        if(MBusControlUnit(channel,Bus[channel].SpyAddr,Bus[channel].SpyBuff) == OK)
                        {
                            SendAnswer(1,CMD_BUS_ACT_ADDR);
                        }
                        else
                        {           
                            SendAnswer(0,CMD_BUS_ACT_ADDR);
                        }
                    }
                    else  
                    {
                       SendAnswer(RESULT_TYPE_ERR,CMD_BUS_ACT_ADDR); 
                    }
                }                    
				Bus[channel].Cmd = CMD_BUS_PATROL ;			
				break;
			case CMD_BUS_RESET:     
				MBusResetAllSensor(channel);
                memset(&Bus[channel],0,sizeof(struct BusStr));
                MBusOutput(HIGH,channel);  //20200117
                while(0 == System.bConfigOk)
                {
                    OS_Delay(20);
                    MBusCommunionCommand(0,buff,CMD_BUSM_PATROL,channel);     //×¼±¸Êı¾İ
                }
                MBusInit(channel);
                Bus[channel].LoopErrCnt = 0;
                Bus[channel].OverLoadCnt = 0;
                Bus[channel].InitOver = 0x55;//20201224
//                if()
//                {
//                    NVIC_SystemReset();
//                }
                OS_Delay(200);
                Bus[channel].Cmd = CMD_BUS_PATROL ;
				break;
			case CMD_BUS_MUTE:
				MBusMuteAllSensor(channel);
				Bus[channel].Cmd = CMD_BUS_PATROL ;
				break;
            case CMD_BUS_INTERVAL:                
                MBusInterval(channel,Bus[channel].SoundOn);
                Bus[channel].Cmd = CMD_BUS_PATROL ;
                break;
            case CMD_BUS_LEARN:
                MBusLearnSelf(channel);          //ÅĞ¶ÏÊÇ·ñ¼ÆËãÆ½¾ùÖµ
         	    Bus[channel].Cmd = CMD_BUS_PATROL ;
                break;
			default:
				MBusBusPatrol(channel);   //×ÜÏßÑ²¼ì
				break;
		}
        if(channel)
        {           
            if(System.bAutoBak2 != System.bAuto)
            {
                System.bAutoBak2 = System.bAuto;
                if(System.bAuto)
                {
                    alarm.Stru.AlarmType = 250;
                    alarm.Stru.SensorType = 250;
                    alarm.Stru.Address = 1;
                    alarm.Stru.Channel = channel;
                    OS_EVENT_Wait(&Bus[0].EventIdle);
                    MBusLinkageAutoAct(alarm,channel,1);
                }
            }
		}        
        else
        {

            if(System.bAutoBak1 != System.bAuto)
            {
                System.bAutoBak1 = System.bAuto;
                if(System.bAuto)
                {
                    alarm.Stru.AlarmType = 250;
                    alarm.Stru.SensorType = 250;
                    alarm.Stru.Address = 1;
                    alarm.Stru.Channel = channel;
                    MBusLinkageAutoAct(alarm,channel,1);
                }
            }
        }
        MBusDealwithModuleDelay(channel);  
	}
}


void Bus0Task(void)
{
	BusTask(0);
}
void Bus1Task(void)
{
	BusTask(1);
}






uint8 MsOver(uint16 ms,uint16 len)
{
	uint16 i;
	if(Timer.SysMsCount < ms)
    {
        i = Timer.SysMsCount + 1000 - ms;
    }
    else
    { 
        i = Timer.SysMsCount - ms;
    }
    if(i > len)
    {
        return 1;
    }
    else
    {
        return 0;
    }  
	
}

void  SetDisplayData(uint8 data[])
{
	uint16 i,j;
//	uint8 cnt = 0;
	if(data[0] != CMD_BUS_ASK_ALARM)
	{
        return;
    }
    if(data[1] == 0x55)   //found no msg
    {
        System.DisplayNote[0] = 0x0;
        System.DisplayNote[1] = 0x55;
    } 
    else
    {
  		for(i = 0;i < 20;i++)
    	{
            System.DisplayNote[i] = data[i + 1];
		}
	}
    OS_EVENT_Set(&System.EventDisplayRecOk);//20190310
}

uint8 AlarmRepeat(union un_alarm alarm)
{
    uint16 i,j;
    uint8 repeat;//,err;
    
    for(i = 0;i < System.ShareLinkTail;i++)
    {
        repeat = 1;
        for(j = 0;j < 8;j++)
        {
            if(alarm.Array[j] != System.ShareLinkBuff[i].Array[j])
            {
                repeat = 0;
                break;
            }
        }
        if(repeat)
        {
            return repeat;
        }
    }

    return 0;
    
}

extern void MBusHydrantLedAct(union un_alarm alarm,uint8 channel);

void SetAlarmData(uint8 data[])
{
	uint16 i;
	uint16 j;
//    uint8 err = 0;
//	uint8 sensorType;
//	uint8 alarmType;
//	uint8 channel;
//	uint8 addr;
//	uint8 deviceType;
//	uint16 block;
    uint8 mode = 0;
	union un_alarm alarm;
    for(i = 0;i < 10;i++)
    {
        alarm.Array[i] = System.BusRecBuff[i + 4];
    }
	if((ALARM_FIRE == alarm.Stru.AlarmType) || (ALARM_SUPERVISE == alarm.Stru.AlarmType) || (ALARM_FEEDBACK == (alarm.Stru.AlarmType & 0x7f)) || (ALARM_ACT == (alarm.Stru.AlarmType&0x7f)))   //»ğ¾¯»ò¼à¹Ü
	{
        if(AlarmRepeat(alarm))
        {
            return;
        }
        if(ALARM_FEEDBACK == (alarm.Stru.AlarmType & 0x7f))
        {
            MBusHydrantLedAct(alarm,0);
            MBusHydrantLedAct(alarm,1);
        }        
        if(alarm.Stru.AlarmType & 0x80)
        {
            for(i = 0;i < System.ShareLinkTail;i++)
            {
                if(System.ShareLinkBuff[i].Stru.AlarmType == (alarm.Stru.AlarmType & 0x7f))
                {
                    if((System.ShareLinkBuff[i].Stru.Channel == alarm.Stru.Channel)&&
                       (System.ShareLinkBuff[i].Stru.Address == alarm.Stru.Address)&&
                       (System.ShareLinkBuff[i].Stru.Controller == alarm.Stru.Controller)&&(System.ShareLinkBuff[i].Stru.Block == alarm.Stru.Block))
                    {
                        for(j = i;j < System.ShareLinkTail;j++)
                        {
                            System.ShareLinkBuff[j] = System.ShareLinkBuff[j + 1];  //20170313
                        }
                        return ;
                    }
                }
            }
        }
        
        for(i = 0;i < 10;i++)
        {
            System.ShareLinkBuff[System.ShareLinkTail].Array[i] =  alarm.Array[i];
        }
        if(++System.ShareLinkTail >= SHARE_LINK_MAX)
        {
            System.ShareLinkTail = 0;
        }		
        if(alarm.Stru.AlarmType == ALARM_FIRE)
        {
            System.bFire = 1;    
        }
        if(alarm.Stru.AlarmType & 0x7f)
        {
            MBusLinkageAutoAct(alarm,0,1);
            MBusLinkageAutoAct(alarm,1,1);    //20160927 ¼Ó£¬²»ÄÜ¿ç»ØÂ·Áª¶¯
        }
        if(ALARM_FIRE == alarm.Stru.AlarmType)
        {
            if((alarm.Stru.SensorType == TYPE_SMOKE) ||(alarm.Stru.SensorType == TYPE_TEMP))
            {
                for(j = 0;j < LOOP_MAX;j++)
                {
                    for(i = 0;i < ADDR_MAX;i++)
                    {
                        if(0 == SensorAttribute[j][i].bPreFire)
                        {
                            continue;
                        }
                        if(SensorAttribute[j][i].Trait >>6)
                        {                  
                            if(SensorAttribute[j][i].Block == alarm.Stru.Block)
                            {
                                if((j != alarm.Stru.Channel)|| (i + 1 != alarm.Stru.Address))
                                {
                                    if(SensorAttribute[j][i].PreSecondCount < 60)
                                    {
                                        SensorAttribute[j][i].bPreFire = 0;
                                        SensorAttribute[j][i].bFire = 1;
                                        NeatenAlarmInfo(j,i+1,0,ALARM_PRE_FIRE,SensorAttribute[j][i].SensorType,REDUCE); 
                                        NeatenAlarmInfo(j,i+1,0,ALARM_FIRE,SensorAttribute[j][i].SensorType,ADD); 
                                    }
                                }
                            }
                        }
                        else
                        { 
                            if((j != alarm.Stru.Channel)|| (i + 1 != alarm.Stru.Address))    
                            {                        
                                SensorAttribute[j][i].bPreFire = 0;
                                SensorAttribute[j][i].bFire = 1;
                                NeatenAlarmInfo(j,i+1,0,ALARM_PRE_FIRE,SensorAttribute[j][i].SensorType,REDUCE); 
                                NeatenAlarmInfo(j,i+1,0,ALARM_FIRE,SensorAttribute[j][i].SensorType,ADD); 
                            }
                        }

                    }
                }
            }
        }

        
	}
    else if(ALARM_PRE_FIRE == (alarm.Stru.AlarmType & 0x7f))
    {
        if(alarm.Stru.AlarmType == ALARM_PRE_FIRE)   //add
        {
            for(i = 0;i < 8;i++)
            {
                System.PreFireBuff[System.PreFireTotal].Array[i] =  alarm.Array[i];
            }
            if(++System.PreFireTotal >= PRE_FIRE_MAX)
            {
                System.PreFireTotal = 0;
            }
            for(j = 0;j < LOOP_MAX;j++)
            {
                for(i = 0;i < ADDR_MAX;i++)
                {  
                    if(0 == SensorAttribute[j][i].bPreFire)
                    {
                        continue;
                    }
                    if(SensorAttribute[j][i].Trait >> 6)
                    {                  
                        if(SensorAttribute[j][i].Block == alarm.Stru.Block)
                        {
                            if((j != alarm.Stru.Channel)|| (i + 1 != alarm.Stru.Address))
                            {
                                if(SensorAttribute[j][i].PreSecondCount < 60)
                                {
                                    SensorAttribute[j][i].bPreFire = 0;
                                    SensorAttribute[j][i].bFire = 1;
                                    NeatenAlarmInfo(j,i+1,0,ALARM_FIRE,SensorAttribute[j][i].SensorType,ADD); 
                                    NeatenAlarmInfo(j,i+1,0,ALARM_PRE_FIRE,SensorAttribute[j][i].SensorType,REDUCE); 
                                }
                            }
                        }
                    }
                    else
                    {  
                        if((j != alarm.Stru.Channel)|| (i + 1 != alarm.Stru.Address)) 
                        {                            
                            SensorAttribute[j][i].bPreFire = 0;
                            SensorAttribute[j][i].bFire = 1;
                            NeatenAlarmInfo(j,i+1,0,ALARM_FIRE,SensorAttribute[j][i].SensorType,ADD); 
                            NeatenAlarmInfo(j,i+1,0,ALARM_PRE_FIRE,SensorAttribute[j][i].SensorType,REDUCE); 
                        }
                    }

                }
            }
        }
        else  //reduce
        {    
            for(i = 0;i < System.PreFireTotal;i++)
            {             
               if((System.PreFireBuff[i].Stru.Channel == alarm.Stru.Channel)&& (System.PreFireBuff[i].Stru.Address == alarm.Stru.Address))
               {
                    if(System.PreFireBuff[i].Stru.Block == alarm.Stru.Block)
                    {
                        for(j = i;j < System.PreFireTotal;j++)
                        {
                            System.PreFireBuff[j].Stru = System.PreFireBuff[j + 1].Stru;
                        }
                        if(System.PreFireTotal)
                        {
                            System.PreFireTotal--;
                        }                            
                    }
               }
            }
        }
        
    }

}




//uint8 LookupDisplayAlarmAddr(uint8 channel)//,uint8 addr)
//{
//	uint8 i;
//	uint8 j;

////	if(addr > ADDR_MAX)
////	{
////		addr = ADDR_MAX;
////	}
////	else if(addr == 0)
////	{
////		addr = 1;
////	}
//	for(i = 0;i < ADDR_MAX;i++)
//	{
//		if(SensorAttribute[channel][addr - 1].SensorType == TYPE_DISPLAY)
//		{
//			for(j = 0;j < DISPLAY_FIRE_MAX;j++)
//			{
//				if(SensorAttribute[channel][addr - 1].Sensor.Display.FireHead != Bus[channel].DisplayFireTail)
//				{
//					if(SensorAttribute[channel][addr - 1].Block == Bus[channel].ShareLinkBuff[SensorAttribute[channel][addr - 1].Sensor.Display.FireHead].Block)
//					{
//						Bus[channel].DisplayAlarmType = ALARM_FIRE;
//						Bus[channel].FireAddr = addr;
//						return 1;
//					}
//					else
//					{
//						if(++SensorAttribute[channel][addr - 1].Sensor.Display.FireHead >= DISPLAY_FIRE_MAX)
//						{
//							SensorAttribute[channel][addr - 1].Sensor.Display.FireHead = 0;
//						}
//					}
//				}
//				else
//				{
//					break;
//				}
//			}
//			for(j = 0;j < DISPLAY_FAULT_MAX;j++)		
//			{				
//				if(SensorAttribute[channel][addr - 1].Sensor.Display.FaultHead != Bus[channel].DisplayFaultTail)
//				{
//					if(SensorAttribute[channel][addr - 1].Block == Bus[channel].DisplayFaultBuff[SensorAttribute[channel][addr - 1].Sensor.Display.FaultHead].Block)
//					{
//						Bus[channel].DisplayAlarmType = ALARM_FAULT;
//						Bus[channel].FaultAddr = addr;
//						return 1;
//					}
//					else
//					{
//						if(++SensorAttribute[channel][addr - 1].Sensor.Display.FaultHead >= DISPLAY_FAULT_MAX)
//						{
//							SensorAttribute[channel][addr - 1].Sensor.Display.FaultHead = 0;
//						}
//					}
//				}	
//				else
//				{
//					break;
//				}	
//			}
//			return 0;
//		}
//	}
//	else
//	{
//		return 0;
//	}			
//}


uint8 LookupDisplayAlarmAddr(uint8 channel)//,uint8 addr)
{
	uint8 i;
//	uint8 j;
	for(i = 0;i < Bus[channel].DisplayNum;i++)
	{
        if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead != System.ShareLinkTail)
        {
            if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 0) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 1) && 
                ((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block)
                 ||(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block + 1 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block)
                 ||(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block+1)))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 2) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/100 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block/100))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 3) && 
                ((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/100 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block/100)
                 ||((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block + 1)/100 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block/100)
                 ||(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/100 == (System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block+1)/100)))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 4) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/1000 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block/1000))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == 5) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/10000 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Block/1000))
            {
                if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                {
                    Bus[channel].DisplayAlarmType = ALARM_FIRE;
                    Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                    return 1;
                }
                else 
                {
                    if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                    {
                        SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                    }
                }
            }
            else
            {
                if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead >= SHARE_LINK_MAX)
                {
                    SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead = 0;
                }
            }
        }
//        if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultDisplay == 0)
//        {
//            continue;
//        }
//        if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultHead != System.DisplayFaultTail)
//        {
//            if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Mode && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block == System.DisplayFaultBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultHead].Stru.Block))
//            {
//                Bus[channel].DisplayAlarmType = ALARM_FAULT;
//                Bus[channel].FaultAddr = Bus[channel].DisplayArray[i] + 1;
//                return 1;
//            }
//            else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Mode == 0) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].Block/100 == System.DisplayFaultBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultHead].Stru.Block/100))
//            {
//                Bus[channel].DisplayAlarmType = ALARM_FAULT;
//                Bus[channel].FaultAddr = Bus[channel].DisplayArray[i] + 1;
//                return 1;
//            }
//            else
//            {
//                if(++SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultHead >= DISPLAY_FAULT_MAX)
//                {
//                    SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FaultHead = 0;
//                }
//            }
//        }	
    }
	return 0;			
}


void SendAnswer(uint8 result,uint8 cmd)
{
    uint16_t verify;
    uint8 buff[50];
    buff[0] = 0xf5;
	buff[1] = 8;
	buff[2] = System.BusAddress;
	buff[3] = 250;
	buff[4] = result;
    buff[5] = cmd;
    verify = GetCRC(buff, 6);
    buff[6] = verify%256;
    buff[7] = verify/256;
    Uart0SendString(buff,8);
}



// ********************************************************************
// *  º¯ÊıÃû£º      SendPanCmd
// *  ´´½¨ÈÕÆÚ£º    2017Äê03ÔÂ16ÈÕ
// *  ´´½¨ÈË£º      »ÆÁë
// *  º¯Êı¹¦ÄÜ£º    ½ûÖ¹¿ØÖÆÆ÷µÄ²Ù×÷È¨ÏŞ¡£
// *  ĞŞ¸ÄÈÕÆÚ£º    2017Äê03ÔÂ16ÈÕ
// *  ÊäÈë²ÎÊı£º    µØÖ·£¬ÃüÁî£¬Êı¾İ
// *  Êä³ö²ÎÊı£º    ÎŞ
// *  ·µ»ØĞÅÏ¢£º    ÎŞ
// ********************************************************************
void SendBusCmd(uint8 cmd,uint8 dat[],uint8 len)
{
    uint8_t buff[50];
    uint16_t crc;
//    System.BusRecOver = 0;
//    System.BusRecCount = 0;
//    System.BusCmd = cmd;
    uint8 i;
    buff[0] = 0xf5;
    buff[1] = len + 6;
    buff[2] = System.BusAddress; 
    buff[3] = cmd;; //2017
    for(i = 0;i < len;i++)
    {
        buff[4 + i] = dat[i];
    }        
    crc = GetCRC(buff,4 + len);
    buff[4 + len] = crc%256;
    buff[5 + len] = crc/256;
    buff[6 + len] = 0;
    Uart0SendString(buff,len + 6);
    OS_EVENT_Reset(&System.EventSerialRecOk);
//    System.BusEnd = 0;
//    System.BusMs = HAL_GetTick();

}

void PatrolReturn(void)
{
	uint8 i;
	uint8 j;
    uint8 buff[50];
    if(0 == System.bConfigOk)
    {
        buff[0] = 0;   
        SendBusCmd(CMD_BUS_ASK_CONFIG,buff,1);
    }
	else if(System.AlarmTail != System.AlarmHead)     //Èç¹ûÓĞÊı¾İÒª·¢ËÍ
	{
		if(System.AlarmHead >= ALARM_BUFF_MAX)
		{
			System.AlarmHead = 0;
			return;
		}	
        for(i = 0;i < 10;i++)
        {	
            buff[i] = System.AlarmBuff[System.AlarmHead].Array[i];				
        }
        SendBusCmd(CMD_BUS_SEND_ALARM,buff,10);
		if(0 == OS_EVENT_WaitTimed(&System.EventSerialRecOk,50))
		{
			if((System.BusRecBuff[3] == 250) && (System.BusRecBuff[4] == 1)&& (System.BusRecBuff[5] == CMD_BUS_SEND_ALARM))
			{
				if(++System.AlarmHead >= ALARM_BUFF_MAX)
				{
					System.AlarmHead = 0;
				}
			}				
		}
	}
    else if(System.DisplayAskBusy) //send  20190310
    {
        
        for(i = 0;i < 10;i++)
        {	
            buff[i] = System.DisplayBuff[i];				
        }
        SendBusCmd(CMD_BUS_ASK_ALARM,buff,10);
    }
	else
	{
        SendAnswer(1,CMD_BUS_PATROL);
	}

}
extern void MBusAdjustSensor(uint8 channel,uint8 data);
void MBusDealwithBusCmd(uint8 data[])
{	
	uint8 j;
	uint16 i;
	uint8 channel;
	uint8 addr;	
	uint8 sensorType;
	uint16 block;
	uint8 buff[50];
//    uint16 verify;
    uint8 result;
    System.BusRecCnt = 0;
    
	switch(data[0])
	{
		case CMD_BUS_PATROL:         //
			System.TimeBuff[0] = data[2];
			System.TimeBuff[1] = data[3];
			System.TimeBuff[2] = data[4];
			System.TimeBuff[3] = data[5];
			PatrolReturn();
			break;
	    case CMD_BUS_ASK_ALARM:         //
            SendAnswer(1,CMD_BUS_ASK_ALARM); //20180930
			SetDisplayData(data);
			break;
		case CMD_BUS_BROADCAST_ALARM:
            SendAnswer(1,CMD_BUS_BROADCAST_ALARM);
            if(System.bConfigOk)
            {
                SetAlarmData(data);
            }
			break;
		case CMD_BUS_ASK_VERSION:
			buff[0] = System.ActualVersion;
            SendBusCmd(CMD_BUS_ASK_VERSION,buff,1); 
			break;
		case CMD_BUS_CONFIG:    //broadcast 
			if(data[1]&0x01)   //ÊÖ×Ô¶¯
			{
				System.bAuto = 1;
			}
			else
			{
				System.bAuto = 0;
			}
            if(data[1]&0x02)   //Éù¹â×Ô¶¯
			{
				System.bSoundAuto = 1;
			}
			else
			{
				System.bSoundAuto = 0;
			}
            if(data[1]&0x04)   //
			{
				System.bUnProgramCheck = 1;
			}
			else
			{
				System.bUnProgramCheck = 0;
			}
            if(data[1]&0x08)   //
			{
				System.bZhengYa = 1;
			}
			else
			{
				System.bZhengYa = 0;
			}
            if(data[1]&0x10)   //
			{
				System.bPaiYan = 1;
			}
			else
			{
				System.bPaiYan = 0;
			}
            if(data[1]&0x20)   //
			{
				System.bXiaoFang = 1;
			}
			else
			{
				System.bXiaoFang = 0;
			}
            if(data[1]&0x40)   //
			{
				System.bYingJi = 1;
			}
			else
			{
				System.bYingJi = 0;
			}
//            if(data[1]&0x80)   //20190301 add
//			{
//				System.bDisplayNote = 1;
//			}
//			else
//			{
//				System.bDisplayNote = 0;
//			}
            SendAnswer(1,CMD_BUS_CONFIG);
            System.CloseGate = data[2];
            System.SmokeGate = data[3];
            System.TempGate = data[4];
            System.Trait = data[5];
            System.OverSecond = data[6];
            if((System.OverSecond < 15) ||(System.OverSecond > 120))
            {
                System.OverSecond = 80;
            }
            System.Capacity[0] = data[7];
            Bus[0].Capacity = data[7];
            Bus[1].Capacity = data[8];
            System.Capacity[1] = data[8];
            System.MethaneGate = data[9];
			System.bConfigOk = 1;
			break;
		case CMD_BUS_ASK_TYPE:
			buff[0] = TYPE_BUS;		
			SendBusCmd(CMD_BUS_ASK_TYPE,buff,1); 
			break;
		case CMD_BUS_RESET:
//            OS_Delay(100);  //20190612
            Bus[0].Cmd = CMD_BUS_RESET ;
		    Bus[1].Cmd = CMD_BUS_RESET ;
////            LPC_RTC->GPREG2 = 0x55;  
            SystemDataInit();        
            System.BusAddress = (LPC_GPIO2->FIOPIN0 &0x0f) + 1;
            System.ActualVersion = VISION;
//            BusDataInit();  
            FaultRedisplay(0);
            FaultRedisplay(1);
			break;
        case CMD_BUS_HARD_RESET:    
            OS_Delay(100);//20190612
            NVIC_SystemReset();
            break;
		case CMD_BUS_ASK_ID:
			buff[0] = System.Id[0];
			buff[1] = System.Id[1];
			buff[2] = System.Id[2];
			buff[3] = System.Id[3];
            buff[4] = System.Id[4];
            SendBusCmd(CMD_BUS_ASK_ID,buff,5);        
			break;
		case CMD_BUS_ISOLATE:
            SendAnswer(1,CMD_BUS_ISOLATE);
			break;
//        case CMD_BUS_SET_VALUE:
//            channel = data[1];
//            addr = data[2];
//            if(channel > 1)
//			{
//                buff[0] = 0;
//				buff[1] = 0;
//				buff[2] = 0;
//                Bus[channel].Cmd = CMD_BUS_SET_VALUE;
//                Bus[channel].SpyAddr = addr;
//                SendBusCmd(CMD_BUS_ASK_VALUE,buff,8);
//				return;
//			}
//            			channel = data[2];
//			if(channel >= LOOP_MAX)
//			{
//				return;
//			}
//			addr = data[3];
//			if(addr == 0 || addr > ADDR_MAX)
//			{
//				return;
//			}
//            Bus[channel].ActData = data[4]?1:0;
//			Bus[channel].ActAddr = addr;
//			Bus[channel].Cmd = CMD_BUS_ACT_ADDR; 
//            break;
		case CMD_BUS_ASK_STATUS:
			buff[0] = System.ActualVersion;        
            SendBusCmd(CMD_BUS_ASK_STATUS,buff,1);
			break;
		case CMD_BUS_ASK_VALUE:
            channel = data[1];
			if(channel > 1)
			{
                buff[0] = 0;
				buff[1] = 0;
				buff[2] = 0;
                Bus[channel].Cmd = CMD_BUS_ASK_VALUE;
                Bus[channel].SpyAddr = addr;
                SendBusCmd(CMD_BUS_ASK_VALUE,buff,8);
				return;
			}
            addr = data[2];
			if(addr > ADDR_MAX || addr == 0)
			{
                buff[0] = 0;
				buff[1] = 0;
				buff[2] = 0;
                Bus[channel].Cmd = CMD_BUS_ASK_VALUE;
                Bus[channel].SpyAddr = addr;
                SendBusCmd(CMD_BUS_ASK_VALUE,buff,8);
				return;
			}
			if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TEMP)
			{
				buff[0] = SensorAttribute[channel][addr - 1].Sensor.Temp.ValueOut;;
				buff[1] = SensorAttribute[channel][addr - 1].Sensor.Temp.ValueIn;
				buff[2] = SensorAttribute[channel][addr - 1].Sensor.Temp.Average;
			}
			else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_SMOKE)
			{
				buff[0] = SensorAttribute[channel][addr - 1].Sensor.Smoke.Value1;
				buff[1] = SensorAttribute[channel][addr - 1].Sensor.Smoke.Value2;
				buff[2] = SensorAttribute[channel][addr - 1].Sensor.Smoke.Average;
			}
            else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_PRESSURE)
			{
				buff[0] = SensorAttribute[channel][addr - 1].Sensor.Module.Value1;
				buff[1] = SensorAttribute[channel][addr - 1].Sensor.Module.Value2;
			} 
            else if((SensorAttribute[channel][addr - 1].SensorType >= TYPE_CREEPAGE)&&(SensorAttribute[channel][addr - 1].SensorType <= TYPE_COMPLEX))
			{
                
                buff[0] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] &0x7fff)%256;
                buff[1] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0]&0x7fff)/256;
                buff[2] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1]&0x7fff)%256;
                buff[3] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1]&0x7fff)/256;
                buff[4] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2]&0x7fff)%256;
                buff[5] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2]&0x7fff)/256;
                buff[6] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3]&0x7fff)%256;
                buff[7] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3]&0x7fff)/256;

			}
            else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_METHANE)||(SensorAttribute[channel][addr - 1].SensorType == TYPE_CO))
			{
                
                buff[0] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value1%256;
                buff[1] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value1/256;
                buff[2] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value2%256;
                buff[3] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value2/256;
                buff[4] = SensorAttribute[channel][addr - 1].Gate8;
                buff[5] = 0;
                buff[6] = 0;
                buff[7] = 0;

			}
            else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VOLTAGE)
			{
                
                buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]%256;
                buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]/256;
                buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]%256;
                buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]/256;
                buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]%256;
                buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]/256;
                buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]%256;
                buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]/256;
                
                buff[8] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4]%256;
                buff[9] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4]/256;
                buff[10] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[5]%256;
                buff[11] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[5]/256;

			}
            else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VOLTAGE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_CURRENT) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VA))
			{
                
                buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]%256;
                buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]/256;
                buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]%256;
                buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]/256;
                buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]%256;
                buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]/256;
                buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]%256;
                buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]/256;
                buff[8] = 0;
                buff[9] = 0;
                buff[10] = 0;
                buff[11] = 0;

			}
            else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_BI_CLOSE )|| (SensorAttribute[channel][addr - 1].SensorType == TYPE_CLOSE ))
			{
				buff[0] = SensorAttribute[channel][addr - 1].Sensor.Module.Value1;
				buff[1] = SensorAttribute[channel][addr - 1].Sensor.Module.Value2;
			}
            else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
			{
                
                buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]%256;
                buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0]/256;
                buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]%256;
                buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1]/256;
                buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]%256;
                buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2]/256;
                buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]%256;
                buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3]/256;
                buff[8] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4]%256;
                buff[9] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4]/256;
                buff[10] = 0;
                buff[11] = 0;

			}
            else
            {
                buff[0] = 0;
				buff[1] = 0;
				buff[2] = 0;
            }
            Bus[channel].Cmd = CMD_BUS_ASK_VALUE;
			Bus[channel].SpyAddr = addr;
            SendBusCmd(CMD_BUS_ASK_VALUE,buff,12);
			break;				
		case CMD_BUS_LOGIN:
			channel = data[1];
			if(channel > 1)
			{
				channel = 1;
			}
            Bus[channel].Login = 1;
            Bus[channel].RecordCountBak = 0;
            Bus[channel].RecordCount = 0; 
            Bus[channel].Cmd = CMD_BUS_LOGIN ;
            SendAnswer(1,CMD_BUS_LOGIN);
            for(i = 0;i < 200;i++)
            {
                Bus[channel].SensorRecord[i].IdArray[0] = 0;
            }                
			break;
		case CMD_BUS_LOGIN_ESC:
			channel = data[1];
			if(channel > 1)
			{
				channel = 1;
			}            
            Bus[channel].RecordCountBak = 0;
            Bus[channel].RecordCount = 0; 
			Bus[channel].Login = 0;
			Bus[channel].Cmd = CMD_BUS_LOGIN_ESC ;
			SendAnswer(1,CMD_BUS_LOGIN_ESC);	
			break;
		case CMD_BUS_RETURN_ID:
			channel = data[1];
			if(channel >= LOOP_MAX)
			{
//                buff[0] = 0;
//				buff[1] = 0;
//				buff[2] = 0;
//                SendBusCmd(CMD_BUS_RETURN_ID,buff,6);
				return;
			}
			addr = data[2];      //1-250
			if(addr >= ADDR_MAX )
			{
//                buff[0] = 0;
//				buff[1] = 0;
//				buff[2] = 0;
//                SendBusCmd(CMD_BUS_RETURN_ID,buff,6);
				return;
			}	
			if(Bus[channel].Login)
			{
				
				if(data[2] > Bus[channel].RecordCount)
				{
					buff[0] = 0;
                	buff[1] = 0;
                	buff[2] = 0;
                	buff[3] = 0;
                    
				}
				else
				{
					for(i = 0;i < 5;i++)
					{
						buff[i] = Bus[channel].SensorRecord[addr].IdArray[i]; 
					}
					buff[5] = Bus[channel].SensorRecord[addr].Address;    
                }
                SendBusCmd(CMD_BUS_RETURN_ID,buff,6);
			}
			break;
		case CMD_BUS_SET_ADDR:
            channel = data[1];
			if(channel >= LOOP_MAX)
			{
				return;
			}
			CopyString(Bus[channel%2].SensorID,&data[2],MAX_NUM_LENGTH + 1);
		    Bus[channel%2].SpyAddr = data[7];
			Bus[channel%2].Cmd = CMD_BUS_SET_ADDR; 
			break;																											
		case CMD_BUS_LEARN:
            SendAnswer(1,CMD_BUS_LEARN);
//			MBusLearnSelf(0);          //ÅĞ¶ÏÊÇ·ñ¼ÆËãÆ½¾ùÖµ
//            MBusLearnSelf(1);
        	Bus[0].Cmd = CMD_BUS_LEARN ;   //20181021
		    Bus[1].Cmd = CMD_BUS_LEARN ;
        
			break;
		case CMD_BUS_ADJUST:
            SendAnswer(1,CMD_BUS_ADJUST);
			MBusAdjustSensor(0,data[1]);          
            MBusAdjustSensor(1,data[1]);
			break;        
        
        case CMD_BUS_SET_ID:
            if(data[1] == 96)//»Ø»ØÂ·°å
            {
                System.Id[0] = data[1];
                System.Id[1] = data[2];
                System.Id[2] = data[3];
                System.Id[3] = data[4];
                System.Id[4] = data[5];               
            }
            else
            {
                break;
            }
            SendAnswer(1,CMD_BUS_SET_ID);
            break;
		case CMD_BUS_SET_LED:
			channel = data[1];
			if(channel >= LOOP_MAX)
			{
				return;
			}
			if(data[2] == 0 || data[2] > ADDR_MAX)
			{
				return;
			}
		    Bus[channel].LedAddr = data[2];
			Bus[channel].LedData = data[3];
			Bus[channel].Cmd = CMD_BUS_SET_LED; 
			break;
            
        case CMD_BUS_SET_PROG://202010
            			
			if((data[1] > ADDR_MAX)&&(data[1] < 3))
			{
				return;
			}
		    Bus[0].SpyAddr = data[1];
            for(i = 0;i < 9;i++)
            {
                Bus[0].SpyBuff[i] = data[2 + i];
//                System.GatewayProData[data[1] - 3][data[2]*8 + i] = data[3 + i];//20201220
            }
			Bus[0].Cmd = CMD_BUS_SET_PROG; 
            
            break;
			
		case CMD_BUS_QUERY_HISTORY:
		   	channel = data[1];
			if(channel >= LOOP_MAX)
			{
				return;
			}
			if(data[2] == 0 || data[2] > ADDR_MAX)
			{
				return;
			}
		    Bus[channel].SpyAddr = data[2];
            Bus[channel].SpyBuff[0] = data[3];
			Bus[channel].SpyBuff[1] = data[4];	
			Bus[channel].Cmd = CMD_BUS_QUERY_HISTORY; 
			break;
		case CMD_BUS_MUTE:
			Bus[0].Cmd = CMD_BUS_MUTE ;
		    Bus[1].Cmd = CMD_BUS_MUTE ;
			SendAnswer(1,CMD_BUS_MUTE);		
			break;
        case CMD_BUS_INTERVAL:
            Bus[0].SoundOn = data[1];
            Bus[1].SoundOn = data[1];
			Bus[0].Cmd = CMD_BUS_INTERVAL ;
		    Bus[1].Cmd = CMD_BUS_INTERVAL ;
			SendAnswer(1,CMD_BUS_INTERVAL);		
			break;
//		case CMD_BUS_SET_TIME:
//			SensorAttribute[channel][addr-1].Sensor.Display.bSendTime = 1;
//			SendAnswer(1,CMD_BUS_SET_TIME);		
//			break;

		case CMD_BUS_ACT_ADDR:
            if(data[1] > LOOP_MAX)
            {                			
                addr = data[1];
                if(addr == 0 || addr > ADDR_MAX)
                {
                    return;
                }			
                Bus[0].SpyAddr = addr;//data[3];
                Bus[0].SpyBuff[0] = data[2];
                Bus[0].SpyBuff[1] = data[3];
                Bus[0].SpyBuff[2] = data[4];
                Bus[0].Cmd = CMD_BUS_LINKAGE;
              
            }
            else
            {  
                channel = data[2];
                if(channel >= LOOP_MAX)
                {
                    return;
                }
                addr = data[3];
                if(addr == 0 || addr > ADDR_MAX)
                {
                    return;
                }
                Bus[channel].ActData = data[4]?1:0;
                Bus[channel].ActAddr = addr;
                Bus[channel].Cmd = CMD_BUS_ACT_ADDR; 

            }
			break;
		case CMD_BUS_ACT_BLOCK:					
			block = data[2] + data[3] *256;
			if((block == 0)||(block > 64999))
			{
                SendAnswer(0,CMD_BUS_ACT_BLOCK);
				return;
			}
            SendAnswer(1,CMD_BUS_ACT_BLOCK);
            for(j = 0;j < 2;j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(block == SensorAttribute[j][i].Block)
                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {
                            if(SensorAttribute[j][i].SensorType == TYPE_OUTPUT 
                                || SensorAttribute[j][i].SensorType == TYPE_PRESS_GATEWAY   //20191222 add
                                || SensorAttribute[j][i].SensorType == TYPE_INOUTPUT 
                                || SensorAttribute[j][i].SensorType == TYPE_SOUND_LIGHT
                                || SensorAttribute[j][i].SensorType == TYPE_DIRECT_MODULE)
                            {
                                SensorAttribute[j][i].ControlByte = data[4]?1:0; 
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i+1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }                            
                    }
                }
			}	
			break;
		case CMD_BUS_ACT_TYPE:
			sensorType = data[1];			
            block = data[2] + data[3] *256;
			if((block == 0)||(block > 64999))
			{
                SendAnswer(0,CMD_BUS_ACT_BLOCK);
				return;
			}
			if((sensorType != TYPE_PRESS_GATEWAY)&&(sensorType != TYPE_INOUTPUT) && (sensorType != TYPE_SOUND_LIGHT) && (sensorType != TYPE_OUTPUT) && (sensorType != TYPE_DIRECT_MODULE))
			{
                SendAnswer(0,CMD_BUS_ACT_TYPE);
				return ;
			}
            for(j = 0;j < 2;j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                    {
                        if((sensorType == SensorAttribute[j][i].SensorType) &&((block == SensorAttribute[j][i].Block)|| (block == SensorAttribute[j][i].TwinBlock)))
                        {
                            SensorAttribute[j][i].ControlByte = data[4]?1:0; 
                            Bus[j].ControlBuff[Bus[j].ControlTail] = i+1;
                            if(++Bus[j].ControlTail > ADDR_MAX)
                            {
                                Bus[j].ControlTail = 0;
                            } 
                        }
                    }
                }	
            }
			SendAnswer(1,CMD_BUS_ACT_TYPE);		
			break;
            
            
            
//         case CMD_BUS_LINKAGE:

//			addr = data[1];
//            if(addr == 0 || addr > ADDR_MAX)
//			{
//				return;
//			}			
//            Bus[0].SpyAddr = Bus[1].SpyAddr = addr;//data[3];
//            Bus[0].SpyBuff[0] = Bus[1].SpyBuff[0] = data[2];
//			Bus[0].SpyBuff[1] = Bus[1].SpyBuff[1] = data[3];
//            Bus[0].SpyBuff[2] = Bus[1].SpyBuff[2] = data[4];
//			Bus[0].Cmd = Bus[1].Cmd = CMD_BUS_LINKAGE;
//            
//			break;
         case CMD_BUS_ENERGENCY:
             
            if((Bus[0].InitOver == 0x55)&& (Bus[1].InitOver == 0x55))//2020122
            {
                SendAnswer(1,CMD_BUS_ENERGENCY);
            }   
            else
            {
                if(0 == System.bConfigOk)
                {
                    buff[0] = 0;   
                    SendBusCmd(CMD_BUS_ASK_CONFIG,buff,1);
                }
                else
                {
                    SendAnswer(0,CMD_BUS_ASK_CONFIG);
                }
                break;
            }    
            for(j = 0;j < 2;j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                    {
                        if((TYPE_INDICATOR_LIGHT <= SensorAttribute[j][i].SensorType)&&(SensorAttribute[j][i].SensorType <= TYPE_EPS))
                        {
                            if(SensorAttribute[j][i].SensorType != TYPE_EPS)//20200724
                            {
                                if(data[1])
                                {
                                    SensorAttribute[j][i].ControlByte = 1;//data[1]&0x03;//20200715 
                                }
                                else
                                {
                                    SensorAttribute[j][i].ControlByte = 0;//data[1]&0x03;//20200715 
                                }
                            }
                            else
                            {
                                SensorAttribute[j][i].ControlByte = data[1]&0x03;//20200715 
                            }
                            
                            Bus[j].ControlBuff[Bus[j].ControlTail] = i+1;
                            if(++Bus[j].ControlTail > ADDR_MAX)
                            {
                                Bus[j].ControlTail = 0;
                            } 
                        }
                    }
                }	
            }
				
			break;
            
		case CMD_BUS_DATA_IN:
			SendAnswer(1,CMD_BUS_DATA_IN);	
			for(i = 0; i < 12; i++)
			{
                Bus[0].ProgData[data[1]].Array[i] = data[i + 2];
                Bus[1].ProgData[data[1]].Array[i] = data[i + 14];
			}
			break;
        case CMD_BUS_DIY_DATA_IN:
            if(data[1] < 64)
            {
                SendAnswer(1,CMD_BUS_DIY_DATA_IN);	
                for(i = 0; i < 32; i++)
                {
                    BusCombineLogic[data[1]][i] = data[i + 2];
                }
            }
            else
            {
                SendAnswer(0,CMD_BUS_DIY_DATA_IN);	
            }
			break;
		default:
             SendAnswer(0,data[0]);
			break;
	}
	OS_EVENT_Reset(&System.EventSerialRecOk);
//	System.CanRecCnt = 0;
	
}



extern void MBusDealwithPreFire(void);
extern void MBusCalculateAverage(uint8 channel);
void MainTask(void);
//uint8 testdat;
void MainTask(void) 
{  
    uint8 secondBak;
	uint16 i;
//    uint8 dat;
    uint8 j;
	uint8 channel;
//    uint8 intervalSecond;
    uint8 intervalCount;
    uint8 data[50];	
	InitAllBusBoard();
    System.Version = 0x10;           //ËÍ¼ì°æ±¾
    System.ActualVersion = VISION;            //Êµ¼Ê°æ±¾£¬1.3°æ±¾
 	OS_CREATETASK(&TCBBUS0, "Bus0Task", Bus0Task, TASKPRIO_BUS0, StackBus0);
 	OS_CREATETASK(&TCBBUS1, "Bus1Task", Bus1Task, TASKPRIO_BUS1, StackBus1);
    LPC_GPIO2->FIODIR0 = 0;
    System.BusAddress = (LPC_GPIO2->FIOPIN0 &0x0f) + 1;
//    if(LPC_RTC->GPREG2 == 0x55)
//    {
//        System.OverSecond = 15;
//        LPC_RTC->GPREG2 = 0;        
//    }
//    else
//    {
//        System.OverSecond = 80;
//        LPC_RTC->GPREG2 = 0;
//    }
//    
    System.OverSecond = 80;
	while(1)
	{
        FeedWatchDog();	 //Î¹¹·     
        if(secondBak != Timer.SecondCount)
        {
            secondBak = Timer.SecondCount;
            MBusDealwithPreFire();
        }
		if(++channel >= LOOP_MAX)
		{
			channel = 0;
		}     
        if(0 == OS_EVENT_WaitTimed(&System.EventSerialRecOk,5))
		{
            if((System.BusRecBuff[0] == 0xf5) && ((System.BusRecBuff[2] == System.BusAddress)||(System.BusRecBuff[2] == 0x55)))
            {
                if((System.BusRecBuff[1] < 50)&&(System.BusRecBuff[1] > 4))
                {
                    if((System.BusRecBuff[System.BusRecBuff[1] - 1]*256 + System.BusRecBuff[System.BusRecBuff[1] - 2]) == GetCRC(System.BusRecBuff,System.BusRecBuff[1] - 2))
                    {
                        for(i = 0;i < System.BusRecBuff[1] - 5 ;i++)
                        {
                            data[i] = System.BusRecBuff[i + 3];
                        }
                        LPC_GPIO2->FIOCLR1 = 0x10;//light                        
                        MBusDealwithBusCmd(data);             //´¦Àí×ÜÏßÃüÁî
                        LPC_GPIO2->FIOSET1 = 0x10;//light
                    }
                    else
                    {
                        channel = 1;
                    }
                }
                else
                {
                    channel = 2;
                }
            }
            else
            {
                channel = 0;
            }
		}			
//		if(0 == Bus[channel].DisplayDataReady)
//		{
//			Bus[channel].DisplayDataLookupOk = LookupDisplayAlarmAddr(channel);
//		}
//        if(System.bSoundInterval)
//        {
//            
//            if(SecondOver(Timer.IntervalSecond,15))
//            { 
//                Timer.IntervalSecond = Timer.SecondCount;
//                intervalCount++;  
//                if(intervalCount%2)
//                {
//                    Bus[0].SoundOn = 1;
//                    Bus[1].SoundOn = 1;
//                }
//                else
//                {
//                    Bus[0].SoundOn = 0;
//                    Bus[1].SoundOn = 0;
//                }
//            }
//        }
	}		
}
  void CopyString(uint8 *s,uint8 *s1,uint16 len)
  {
        while(len--)
        {
            *s = *s1;
            s++;
            s1++;
        }
        return;
  }
  
void StringCopy(uint8 *s,uint8 *str)
{
	while(*str != '\0')
    {
		*s = *str;
		s++;
        str++;
	}
    return;
} 

void NeatenAlarmInfo(uint8 channel,uint8 address,uint8 subAddr,uint8 alarmType,uint8 sensorType,uint8 add)
{
    uint8 channelBak;
    OS_EnterNestableInterrupt();
    channelBak = channel;
    channel &= 0x03;//0x1f;
	if(channel >= LOOP_MAX)
	{
		channel = 0;
	}
	if(address > ADDR_MAX || address == 0)
	{
		address = 1;
	}
	if(System.AlarmTail >= ALARM_BUFF_MAX)
	{
		System.AlarmTail = 0;
	}
	if(add)
	{
		System.AlarmBuff[System.AlarmTail].Stru.AlarmType = alarmType & 0x7f;
	}
	else
	{
		System.AlarmBuff[System.AlarmTail].Stru.AlarmType = 0x80|alarmType;
	}
       
    if((sensorType >= TYPE_INDICATOR_LIGHT) && (sensorType <= TYPE_INDICATOR_FLOOR_D))   //20200616     
    {
        if(alarmType == ALARM_LIGHT_ERR)
        {        
            if(add)
            {
                SensorAttribute[channel][address - 1].Status = 0x04;
            }
            else
            {
                SensorAttribute[channel][address - 1].Status = 0;
            }
        }    
        if(alarmType == ALARM_EMERGENCY) 
        {        
            if(add)
            {
                SensorAttribute[channel][address - 1].Status = 0x01;
            }
            else
            {
                SensorAttribute[channel][address - 1].Status = 0;
            }
        }
        
        if(alarmType == ALARM_SHORT) 
        {        
            if(add)
            {
                SensorAttribute[channel][address - 1].Status = 0x04;
            }
            else
            {
                SensorAttribute[channel][address - 1].Status = 0;
            }
        }
        if(alarmType == ALARM_CHARGE) 
        {        
            if(add)
            {
                
                if(SensorAttribute[channel][address - 1].Status == 0)
                {
                    SensorAttribute[channel][address - 1].Status = 0x08;
                }
            }
            else
            {
//                
//                if(SensorAttribute[channel][address - 1].Status == 0x08)
//                {
                    if((SensorAttribute[channel][address - 1].Sensor.Module.bOutAct)|| (SensorAttribute[channel][address - 1].Sensor.Module.bOutAct2))//20200727 add
                    {
                        SensorAttribute[channel][address - 1].Status = 0x01;
                    }
                    else
                    {
                        SensorAttribute[channel][address - 1].Status = 0;
                    }
//                }
            }
        }
        if((alarmType == ALARM_FAULT)||(alarmType == ALARM_TYPE_ERR)) 
        {        
            if(add)
            {
                SensorAttribute[channel][address - 1].Status = 0x04;
            }
            else
            {
                SensorAttribute[channel][address - 1].Status = 0;
            }
        }
                
    }
	System.AlarmBuff[System.AlarmTail].Stru.Controller = subAddr;
	System.AlarmBuff[System.AlarmTail].Stru.SensorType = sensorType;
	System.AlarmBuff[System.AlarmTail].Stru.Address = address;
  
    if((sensorType >= TYPE_CREEPAGE)&& (sensorType <= TYPE_COMPLEX))     //20180707
    {
        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1].Sensor.Leak.Value[channelBak >> 5]&0x7fff;//20190626 channel change to channelBak
    }
    else if((sensorType == TYPE_METHANE)||(sensorType == TYPE_CO))    //20180707
    {
        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1].Sensor.Methane.Value1;
    }
    else if(sensorType == TYPE_SMOKE)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1].Sensor.Smoke.Value1;
    }
    else if(sensorType == TYPE_TEMP)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1].Sensor.Temp.ValueOut;
    }
    else if(sensorType == TYPE_PRESSURE)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1].Sensor.Module.Value1;
    }
    
//    else
//    {
////        System.AlarmBuff[System.AlarmTail].Stru.Current = SensorAttribute[channel][address - 1]..Cluster;   2017
//    }
	System.AlarmBuff[System.AlarmTail].Stru.Block = SensorAttribute[channel][address - 1].Block ;
	System.AlarmBuff[System.AlarmTail].Stru.Channel = channelBak + (System.BusAddress - 1) * 2;
	if((sensorType == TYPE_INOUTPUT) || (sensorType == TYPE_OUTPUT) || (sensorType == TYPE_DIRECT_MODULE))
	{
		System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
	}
	else if(sensorType == TYPE_INPUT)
	{
		System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
	}
    else if(sensorType == TYPE_INTERFACE)
    {
        System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
    }
    else
    {
          System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Status;
    }
	if(++System.AlarmTail >= ALARM_BUFF_MAX)
	{
		System.AlarmTail = 0;
	}
    OS_LeaveNestableInterrupt();
}







