
// Copyright (C) Securefire  2014

/*----------------Current Version info------------------------------------------------------------
  Target :           HC32F460
  Fosc:              12.00000Mhz
  Hardware Version： V1.0
  Software Version:  V1.0
  Logs:
------------------------Release Notes------------------------------------------------------
  Version      When       Who     HardWare Version      Description

  V1.0      2021.08.15    黄岭       V1.0

----------------------------------------------------------------------------- */

#define VISION                          10//45//44

//20180108   V1.1 显示盘接收字节不对，出现少了前两个字节，所有的快速报警改为直接驱动，显示盘不再接收时间信息。
//20180115   V1.2  回路板增大短路检测优化，减少显示盘的地址下发功能选择，接收数据只有3个字节
//20180207   V1.3  增加点位控制判断，回路板发送显示盘为4个字节，含有时间，
//20180316   V1.4  手动启动后，不能再启动,手动启动没有标记
//20180614   V1.5  出现回路板通讯故障，信息发错时，不返回。增加了消火栓按钮的点灯功能。
//20180614   V1.6  登录200个，出现不退出。原历为增加了一个0的返回
//20160619   V1.7  报警速度慢，消火栓点灯加了灭灯
//20180720   V1.8  电源不能正常更新，防火 门不能正常更新的问题
//20180724   V1.9  电源通讯故障时，报未知，电源复位20S要重建
//20180816   V2.0  防火门开关不对，增加故障延时可以设置
//20180811   V2.1  防火门左门不能正常显示故障
//20180815   V2.2  接收存在相互干扰。增加软件滤波
//20180815   V2.3  回路板增加高区等相同区动作的功能。
//20180820   V2.4  未编程检测为关时，不能正常联动，输入模块增加类型，中继模块增加类型
//20180827   V2.5  拉加电压电流传感器功能。
//20180828   V2.6  增加火灾显示盘的半区，前区等显示功能，增加调试不启动排烟阀和风阀功能
//20180901   V2.7  增加按分区启动，按类型启动。
//20180904   V2.8  增加跨机联动，自定义联动不对的问题,增加电动闭门器功能。
//20180926   V2.9  防火门双门启动增加了两路启动
//20181106   V3.0  增加一个火警和一个消火栓动作
//20190110   V4.4  增加编码中继器功能中不能消失的问题。感温不能报警问题
//20190301   V4.5  修改了总线接收的软件过滤，采用多次采样方式。主要过滤返回的中间干扰。增加了复位软硬选择
//20190311   V4.6  增加显示盘的备注信息显示功能
//20190527   V4.6  两个和不能正常启动，增加一个防火阀反馈联动,增加了编码中继器的容量设置功能,增加防火阀出联动,报温度传感故障的问题
//20190615   V4.7  复位时，接可燃气时，会死
//20190625   V4.8  增加电气火灾的多路探测器的检测。全部只能显示一路信息，修改了M系列长线的不能登录问题?0190812 //20190815 电气火灾探测故障不能自消失，电流计算不对，接的数少，会出现过载
//20190918   V4.9  增加电气火灾多路自动检测功能，M44,增加一点反逻辑，两点反逻辑，两点大区逻辑
//20191125   V5.0  增加逻辑7，并列分区
//20191214   V5.1  增加CO报警,增加余压控制器在火灾报警 中
//20200331   V5.2  增加回路板电流控制时间，优先启动输入输出模块
//20201210   V5.3  修改未编程的集中电源下的灯具都报应急电源未编，
//20201218   V5.6  修改了两火或一消改为两火和一消，修改两火和一压力改为一火一压力开关
//20201221   V5.7  增加地埋灯，双地埋灯，增加传输的直接对接EPS，增加EPS的两个类型表查表，EPS改结构体
//20201229   V5.8  增加bDelay的清除，解决复位后存在在的联动
//20201302   V5.9  联动时没有判断等于0的情况，从而超过范围
//20210707   V6.0  增加两个烟感火警
//20211111   V6.1  增加逻辑联动功能，增加软件处理过流，增加灵敏度可以调节
//20211213   V6.2  修改相同栋和单元不能正常联动的问题
//20211223   V6.3  增加联网无时间，巡检加时间，联动增加EPS机号，联动机号分为机号回路地址分机号，
//20220112   V6.5  增加了三相电压电流的返回等
//                 设置编程数据命令，更改为9-》10个字节，前两个字节为包号，每次发8 个字节
//20220630   V77     复位不能报故障，是因为清除了编程信息,改短路保护，改成能量型，防火门常开加故障，动态采样接收，
//20220926   V78    增加CO的传感故障功能，增加两火和一消，两火或一阀，
//                  修改未编报故障问题
//20221013   V79    手自动多次后不能正常切换，被查重复过滤掉了
//20221126   V80    更改品牌到固定编译,增加栋，单元，层，防烟分区的联动,修改软复位掉电问题
//20230201   V8.1   手报和消火栓检断线功能，增加电话线检线功能
//20230216   V8.3   放开烟感传感故障功能检测
//20230321   V8.4   增加中继模块传值，多开一个ADC
//20230412   V8.6   增加所有逻辑中的两火警不包含一手报，两火警和一消，两火或一阀，放开了中继的多线检测
//20230505   V8.8   修改回路报短路时显示的回路不对
//20230519   V8.9   校准命令异常问题
//20230627   V9.0   修改显示盘的显示范围，修改特殊区与不联动的问题
//20230726   V9.1   修改CO的门限，地库CO要求25ppm报警
//20230816   V9.2   增加自动升级功能防火门闭门器关门故障，平行线问题
//20230916   V9.3   增加广播字节
//20231027   V9.4   改加环线功能,增加0不参与分区联动，增加相关分区联动错误，输入输出模块加声光功能，
//20231222   V9.6   升级后死，没有新建显示 盘的事件，内存存在掉电不消失，自动适应回码，逻辑与的时候，不能正常，缺少设备判断
//20240526   v9.9   增加现场水位盘，co网关报输入线和输出线故障类型转换（以前报交流故障），环形隔离器相关内容更改，三相压流需要14个字节，主板和回路板通讯协议中，数据长度改为14字节
//                  半区联动时两火警非两手报报警
//                  模块的联动逻辑是防火阀时，应只根据输入模块的设备类型来动作，加入了输入模块类型判断
//20240511   v9.9   两火一消存在消火栓先后不同，造成联动不同的问题
//                  模块的联动逻辑分区为0时，不联动
//
//20240607   v10.0  增加总线缓启动功能，上电时、复位时
//                  配1435压流传感器时，下传的阈值不再除以2，配合新的主板软件，全部传输1：1的传输比
//                  当使用防火门闭门器时，当有未编故障时，复位，回路板不掉电，会报故障，通过清除探测器类型实现
//  8回路板，20240628进行测试，8个回路的分别中断测试完成，AD的采集时间基本均匀，AD放在高优先级更好一些，AD的时间大概500ns，编码中断最小400ns，最大的还需要优化
//  20250424  V1.0  增加只有四个探测器时，报警加速


/*-------------------------------------------------------------------------------

  File Name:      Main.c
  Author:         黄岭
  Date:           2017.11.05
  Description:    回路板控制程序。
  function：      初始化系统的数据和引脚配置后，启动双回路线程 ，
  Logs：
----------------------------------------------------------------------------*/
#include "hc32_ddl.h"
#include "bsp.h"
#include "RTOS.h"
//#include "mbus.h"
#include "bsp_time.h"

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/


/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/
//static OS_STACKPTR int StackHP[256], StackMP[256], StackMain[128];  // Task stacks
static OS_STACKPTR int  StackMain[1024];  // Task stacks
static OS_TASK     TCBMAIN;                // Task control blocks
/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/


#include "System.h"
#include "Bus.h"


typedef unsigned          char uint8;
typedef unsigned short    int  uint16;
typedef unsigned          int  uint32;
typedef unsigned       __int64 uint64;
typedef  signed char            int8;



extern uint8_t ResetStatus[LOOP_MAX] __attribute__((section("NO_INIT"), zero_init)); ///< 非0初始化
//extern struct  config_stru Config;
extern void MBusResetAllSensor(uint8 channel, uint8 addr);
#define ON              1
#define OFF     0
extern struct TimeStr Timer;
extern uint8 MBusSetOneAddress(uint8 channel, uint8 addr);

extern uint8 InitAllBusBoard(void);
extern void MBusLinkageAutoAct(union un_alarm alarm, uint8 channel, uint8 add);

extern  struct BusStr   Bus[	LOOP_MAX];
extern uint16 GetCRC(uint8 data[], uint16 len);
extern void SysTickInit(void);
extern void Timer0Init(void);
extern void Timer1Init(void);
extern void Timer2Init(void);
extern void Timer3Init(void);
extern void MBusLearnSelf(uint8 channel, uint8 data);
extern void MBusAdjustSensor(uint8 channel, uint8 data);
extern void Uart0Init(void);


//extern void ReadAllConfig(void);
extern void CalculateAverage(uint8 channel);
extern uint8 SecondOver(uint8 oldSecond, uint8 secondLen);
extern struct data_stru SensorAttribute[LOOP_MAX][ADDR_MAX];
extern void MBusOutput(uint8 cmd, uint8 channel, uint8 mode);

//struct config_stru Config;

static OS_STACKPTR int StackBus0[1024];  /* Task stacks         */
static OS_TASK TCBBUS0;                 /* Task-control-blocks */            /* Task-control-blocks */
static OS_STACKPTR int StackBus1[1024];  /* Task stacks         */
static OS_TASK TCBBUS1;                 /* Task-control-blocks */            /* Task-control-blocks */
static OS_STACKPTR int StackBus2[1024];  /* Task stacks         */
static OS_TASK TCBBUS2;                 /* Task-control-blocks */            /* Task-control-blocks */
static OS_STACKPTR int StackBus3[1024];  /* Task stacks         */
static OS_TASK TCBBUS3;                 /* Task-control-blocks */            /* Task-control-blocks */

struct sys_stru System;
struct RrecordStru SensorRecord[ADDR_MAX];      //用于登录部件，占用8*250=2k，可以放在系统缓冲区内



//extern uint8 BusCombineLogic[CMOBINE_LOGIC_MAX][32];    //20170922


//重要的函数
//处理发来的总线命令
//void MBusDealwithBusCmd(uint8 data[])

//中断0：串口接收

//中断9：串口发送完成
//处理报警信息，放在缓冲队列里
//
//void NeatenAlarmInfo(uint8 channel,uint8 address,uint8 sonAddr,uint8 grandsonAddr, uint8 alarmType,uint8 sensorType,uint8 add)


uint16 const CrcTab[] =
{
    0x0000, 0xc0c1, 0xc181, 0x0140, 0xc301, 0x03c0, 0x0280, 0xc241,
    0xc601, 0x06c0, 0x0780, 0xc741, 0x0500, 0xc5c1, 0xc481, 0x0440,
    0xcc01, 0x0cc0, 0x0d80, 0xcd41, 0x0f00, 0xcfc1, 0xce81, 0x0e40,
    0x0a00, 0xcac1, 0xcb81, 0x0b40, 0xc901, 0x09c0, 0x0880, 0xc841,
    0xd801, 0x18c0, 0x1980, 0xd941, 0x1b00, 0xdbc1, 0xda81, 0x1a40,
    0x1e00, 0xdec1, 0xdf81, 0x1f40, 0xdd01, 0x1dc0, 0x1c80, 0xdc41,
    0x1400, 0xd4c1, 0xd581, 0x1540, 0xd701, 0x17c0, 0x1680, 0xd641,
    0xd201, 0x12c0, 0x1380, 0xd341, 0x1100, 0xd1c1, 0xd081, 0x1040,
    0xf001, 0x30c0, 0x3180, 0xf141, 0x3300, 0xf3c1, 0xf281, 0x3240,
    0x3600, 0xf6c1, 0xf781, 0x3740, 0xf501, 0x35c0, 0x3480, 0xf441,
    0x3c00, 0xfcc1, 0xfd81, 0x3d40, 0xff01, 0x3fc0, 0x3e80, 0xfe41,
    0xfa01, 0x3ac0, 0x3b80, 0xfb41, 0x3900, 0xf9c1, 0xf881, 0x3840,
    0x2800, 0xe8c1, 0xe981, 0x2940, 0xeb01, 0x2bc0, 0x2a80, 0xea41,
    0xee01, 0x2ec0, 0x2f80, 0xef41, 0x2d00, 0xedc1, 0xec81, 0x2c40,
    0xe401, 0x24c0, 0x2580, 0xe541, 0x2700, 0xe7c1, 0xe681, 0x2640,
    0x2200, 0xe2c1, 0xe381, 0x2340, 0xe101, 0x21c0, 0x2080, 0xe041,
    0xa001, 0x60c0, 0x6180, 0xa141, 0x6300, 0xa3c1, 0xa281, 0x6240,
    0x6600, 0xa6c1, 0xa781, 0x6740, 0xa501, 0x65c0, 0x6480, 0xa441,
    0x6c00, 0xacc1, 0xad81, 0x6d40, 0xaf01, 0x6fc0, 0x6e80, 0xae41,
    0xaa01, 0x6ac0, 0x6b80, 0xab41, 0x6900, 0xa9c1, 0xa881, 0x6840,
    0x7800, 0xb8c1, 0xb981, 0x7940, 0xbb01, 0x7bc0, 0x7a80, 0xba41,
    0xbe01, 0x7ec0, 0x7f80, 0xbf41, 0x7d00, 0xbdc1, 0xbc81, 0x7c40,
    0xb401, 0x74c0, 0x7580, 0xb541, 0x7700, 0xb7c1, 0xb681, 0x7640,
    0x7200, 0xb2c1, 0xb381, 0x7340, 0xb101, 0x71c0, 0x7080, 0xb041,
    0x5000, 0x90c1, 0x9181, 0x5140, 0x9301, 0x53c0, 0x5280, 0x9241,
    0x9601, 0x56c0, 0x5780, 0x9741, 0x5500, 0x95c1, 0x9481, 0x5440,
    0x9c01, 0x5cc0, 0x5d80, 0x9d41, 0x5f00, 0x9fc1, 0x9e81, 0x5e40,
    0x5a00, 0x9ac1, 0x9b81, 0x5b40, 0x9901, 0x59c0, 0x5880, 0x9841,
    0x8801, 0x48c0, 0x4980, 0x8941, 0x4b00, 0x8bc1, 0x8a81, 0x4a40,
    0x4e00, 0x8ec1, 0x8f81, 0x4f40, 0x8d01, 0x4dc0, 0x4c80, 0x8c41,
    0x4400, 0x84c1, 0x8581, 0x4540, 0x8701, 0x47c0, 0x4680, 0x8641,
    0x8201, 0x42c0, 0x4380, 0x8341, 0x4100, 0x81c1, 0x8081, 0x4040,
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


void UartSendString(uint8 dat[], uint16 len)//20210821
{

    uint8 i;
    System.BusSendLen = len;
    System.BusSendCnt = 0;
    System.BusRecBuff[4] = 0;
    for(i = 0; i < MAX_SIO_SEND_LENGTH; i++)
    {
        System.BusRecBuff[i] = 0;//20220928
        System.BusSendBuff[i] = dat[i];
    }
    OS_EVENT_Reset(&System.EventSerialSendOk);

    //加一点延时，防止过快发送，主机还没有接收使能
    for(int k = 0; k < 500; k++)
    {
    }
    RS485_DE_SEND();
    ROUTE_USART->DR_f.TDR = dat[0]; //写入数据
    ROUTE_USART->CR1_f.TCIE = Enable;  ///< 接收中断使能
    OS_EVENT_WaitTimed(&System.EventSerialSendOk, 5);

    ROUTE_USART->CR1_f.TCIE = Disable;  ///< 接收中断使能
    LED_ON();


}

//计划增加一条命令，专门用于获取地址，


//往主机串口发送中断
void IRQ009_Handler(void)
{
    OS_EnterNestableInterrupt();
    if ((ROUTE_USART->SR_f.TC != Reset) && (ROUTE_USART->CR1_f.TCIE != Reset))
    {
        if(System.BusSendLen >= MAX_SIO_SEND_LENGTH)
        {
            System.BusSendLen = 0;
        }
        System.BusSendCnt++;
        if(System.BusSendCnt < System.BusSendLen)
        {
            ROUTE_USART->DR_f.TDR = System.BusSendBuff[System.BusSendCnt]; //写入数据
        }
        else
        {
            ROUTE_USART->CR1_f.TCIE = Disable;  ///< 接收中断使能
            RS485_DE_RECEIVE();
            LED_OFF();
            OS_EVENT_Set(&System.EventSerialSendOk);
        }
    }
    OS_LeaveNestableInterrupt();
}



void SystemDataInit(void)
{

//  char *p;
//	p=(void *)(&System);
//	int i;
//	int k;
//	for(i=0;i<sizeof(System);i++)
//	{
//
//	    *p=0;
//		  if(i%100 == 0)
//				  k=0;
//		}
    memset(&System, 0, sizeof(System));



}

void BusDataInit(void)
{
    memset(&Bus[0], 0, sizeof(struct BusStr));
    memset(&Bus[1], 0, sizeof(struct BusStr));

}


struct TimeStr Timer;

//中断处理
uint8_t MBusGetAddr(void)
{

    uint32_t addr = 0;
#if BOARD_2024
    if(READ_ADDRESS1 )
        addr += 1;
    if(	READ_ADDRESS2 )
        addr += 2;
#else

    if(READ_ADDRESS1 == 0)
        addr += 1;
    if(	READ_ADDRESS2 == 0 )
        addr += 2;
#endif
    return addr;

}
uint8_t MBusGetType(void)
{

    return TYPE_BUS;

}



//主板发来的串口接收中断
void IRQ000_Handler(void)
{
    uint8 dat;
//	  LED_ON();
    OS_EnterNestableInterrupt();
    dat = ROUTE_USART->DR_f.RDR;
    switch (System.BusRecCnt)
    {
    case 0:
        if (0xf5 == dat)
        {
            System.BusRecBuff[System.BusRecCnt++] = dat;
        }
        break;
    case 1:
        if (dat >= 6 && dat <= MAX_SIO_RECEIVE_LENGTH)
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
        if(System.BusRecCnt >= MAX_SIO_RECEIVE_LENGTH)
        {
            System.BusRecCnt = 0;
        }
        break;
    }
//    }
//    else if(i == 0x0c)     //超时中断
//    {
//        System.BusRecCnt = 0;
//        OS_EVENT_Set(&System.EventSerialRecOk);
//    }
    OS_LeaveNestableInterrupt();
//		LED_OFF();
}

void IRQ004_Handler(void)
{
    OS_EnterNestableInterrupt();
    if (ROUTE_USART->SR & (1u << 8))  ///< 超时
    {
        ROUTE_USART->CR1_f.CRTOF = 1ul;
        M4_TMR02->BCONR_f.CSTA = 0;
        System.BusRecCnt = 0;
        OS_EVENT_Set(&System.EventSerialRecOk);
    }
    OS_LeaveNestableInterrupt();
}


void FeedWatchDog(void)
{

    __NOP();
}



extern void MBusCommunionCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel);
extern void CheckLine(uint8 channel);
extern uint8 MBusQueryValue(uint8 channel, uint8 addr);

void MBusMuteAllSensor(uint8 channel, uint8 addr) //20231028
{
    uint8 i;
    uint8 buff[8];
    if(channel >= LOOP_MAX)
    {
        channel = 1;
    }
    for(i = 0; i < 3; i++)
    {
        MBusCommunionCommand(addr, buff, CMD_BUSM_MUTE, channel);
        OS_Delay(6);
    }
}


uint16 GetAdcValue(uint8 channel)
{
//	uint16 i;
    uint16 value;
//    OS_EnterInterrupt(); // Inform embOS that interrupt code is running
//	OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
    OS_EnterRegion();
    if(channel)
    {
        value = AdcGetConvertVal(6);
    }
    else
    {
        value = AdcGetConvertVal(4);
    }
    if(value == 4097)
    {
        value = 0;
    }
//	OS_LeaveNestableInterrupt();
    OS_LeaveRegion();
    return value;
}


//uint16 GetCurrent(uint8 channel)
//{
//    uint16 i;
//    uint32_t current = 0;
//    for(i = 0; i < 8; i++)
//    {
//        current += GetAdcValue(channel);
//    }
//    current /= 8;

////    current = GetAdcValue(channel);

//    current = (current * 8) / 10;
//    if(current > 1720)
//    {
//        current -= 1720;
//        return (current * 10);
//    }
//    else
//    {
//        return 0;
//    }

//}
extern uint8 MBusControlUnit(uint8 channel, uint8 addr, uint8 dat[2]); //20201217 add linkage net
extern uint8 MBusSetSensorProg(uint8 addr, uint8 sta[], uint8 channel);
extern void MBusOutEnable(uint8 on_off, uint8 channel, uint8 mode);
extern void CheckBusShort(uint8 channel);
extern uint8 MBusQuerySensorHistory(uint8 channel, uint8 addr, uint8 sta[]); //20201031
extern void SendBusCmd(uint8 cmd, uint8 dat[], uint8 len);

void MBusInterval(uint8 channel, uint8 onOff);
void FaultRedisplay(uint8 channel);
extern uint8 NetControlUnit(uint8 channel, uint8 addr, uint8 dat[4]);
extern void NetTask(uint8 channel);



void OpenTimerA5(void)
{
    M4_TMRA5->BCSTR_f.START = Enable;
}
void CloseTimerA5(void)
{
    M4_TMRA5->BCSTR_f.START = Disable;
}
void PreChargeSlow(uint8 channel, int delay_ms, int pwm)
{
    int i;

    //限制时间
    if(delay_ms < 0 || delay_ms > 50000)
        return;

    Bus[channel].PreChargeStart = 0;

    //先用8V充电，OFF的时候，输出不使能，有上拉400欧姆，时间约1/8总时间

    Bus[channel].PreChargePwm = 0;
    Bus[channel].PreChargeCount = 0;
    Bus[channel].PreChargeStart = 1;

    MBusOutEnable(ON, channel, System.bNetMode);
    //启动定时器A5
    OpenTimerA5();

    //分为100档,从5档开始
    //
    for(i = 0; i < delay_ms; i++) {
        Bus[channel].PreChargeCount = 0;
        if((i % 500) == 0)
        {
            Bus[channel].PreChargePwm =  6 ;
        }
        else
        {
            Bus[channel].PreChargePwm =  pwm ;
            OS_Delay(1);

        }
        if(Bus[channel].IsShort)
        {
            // 在电流大的情况下，继续充电
            if(i > 10 && Bus[channel].AveCurrent > 1000 && Bus[channel].AveCurrent < 5000)
            {
                MBusOutEnable(ON, channel, System.bNetMode);

                i--;
            }
            else if( i > 10 && Bus[channel].AveCurrent >= 5000)
            {
                OS_Delay(4);
                MBusOutEnable(ON, channel, System.bNetMode);
            }

            Bus[channel].AveCurrent = 0;
            Bus[channel].IsShort = 0;
        }

        OS_Delay(1);
    }

    //恢复正常状态
    Bus[channel].PreChargePwm = 0;
    Bus[channel].PreChargeCount = 0;
    Bus[channel].PreChargeStart = 0;

}


//慢速对总线充电
//DelayMs为启动时间，按照时间平均充电时间，保持和原程序兼容

void PreCharge(uint8 channel, int delay_ms)
{
    int i;
//	int delay_bak;

//	delay_bak=delay_ms;

    //限制时间
    if(delay_ms < 0 || delay_ms > 50000)
        return;

    Bus[channel].PreChargeStart = 0;

    MBusOutEnable(ON, channel, System.bNetMode);
    delay_ms = delay_ms - delay_ms / 8 * 2;
    //启动定时器A5
    OpenTimerA5();

    //分为100档,从5档开始
    //
    PreChargeSlow(channel, 50, 2);
    PreChargeSlow(channel, 50, 3);
    PreChargeSlow(channel, 50, 4);
    PreChargeSlow(channel, 50, 5);
    PreChargeSlow(channel, 50, 6);
    PreChargeSlow(channel, 50, 7);

    Bus[channel].PreChargePwm = 0;
    Bus[channel].PreChargeCount = 0;
    Bus[channel].PreChargeStart = 1;


    for(i = 6 * (delay_ms / 100) ; i < (delay_ms / 100 * 95); i++)
    {
        Bus[channel].PreChargeCount = 0;
        int pwm = i * 100 / delay_ms ;
//  		  Bus[channel].PreChargePwm=  i*100/delay_ms ;
        if(pwm < 4)
            Bus[channel].PreChargePwm = 4;
        else Bus[channel].PreChargePwm = pwm;
        if(Bus[channel].PreChargePwm >= 95 )
            Bus[channel].PreChargePwm = 95;
        OS_Delay(1);
    }
    Bus[channel].IsShort = 0;
    //恢复正常状态
    Bus[channel].PreChargePwm = 0;
    Bus[channel].PreChargeCount = 0;
    Bus[channel].PreChargeStart = 0;

    //再输出1/8的高电平时间
    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
    //  OS_Delay(delay_bak/8);



}



extern int null_hram;
extern void test_channel(uint8 channel);
uint16  cubuff[100];
uint16  cucount;
void BusTask(uint8 channel)
{
    uint8 i;
    uint8 buff[10];
    union un_alarm alarm;

    if(channel >= LOOP_MAX)
    {
        channel = LOOP_MAX - 1;
    }

    OS_EVENT_Create(&Bus[channel].EventSendOk);
    OS_EVENT_Create(&Bus[channel].EventReceiveOk);
    OS_EVENT_Create(&Bus[channel].EventIdle);
    Bus[channel].Cmd = CMD_BUS_PATROL;
    MBusOutput(MBUS_LOW, channel, System.bNetMode);
//    MBusOutEnable(ON, channel, System.bNetMode);


//   System.bNetMode = 2;

    while(0 == System.bConfigOk)
    {
        if((Bus[channel].Cmd == CMD_BUS_RESET) || (Bus[channel].Cmd == CMD_BUS_HARD_RESET))
        {
            NVIC_SystemReset();
            break;
        }
        OS_Delay(10);
    }

    if((3 == System.bNetMode) && (1 == channel))  //环路模式20231027
    {
        NVIC_DisableIRQ(Int015_IRQn);
        NVIC_DisableIRQ(Int007_IRQn);
        while(1)
        {
            OS_Delay(10000);
        }
    }
    MBusInit(channel);
    Bus[channel].PreChargeStart = 0;
//预充电，时间先保持一致
    OS_Delay(100 + channel * 300);


    PreCharge(channel, 300);
    Bus[channel].ShortCheck = 0;
//    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
    for(i = 0; i < 10; i++)
    {
        OS_Delay(10);
        CheckBusShort(channel);
    }

    Bus[channel].InitOver = 0x55;
    //网络模式，已不再使用
//    if(1 == System.bNetMode)   //网络模式
//    {
////		M4_TMRA4->PERAR_f.PER = 10;     ///< 10us计数周期
////		M4_TMRA3->PERAR_f.PER = 10;     ///< 10us计数周期
//        while(1)
//        {
//            OS_Delay(2);
//            NetTask(channel);
//        }
//    }
    MBusControlType3(channel, 1);
    Bus[channel].Model3Count = 0;


    while(1)
    {



//        if(channel == 0) {
//            while(1) {
//                MBusCommunionCommand(1, buff, CMD_BUSM_PATROL, channel);  //准备数据


//            }
//        }

        if(Bus[channel].Model3Count <= 200)
            Bus[channel].Model3Count++;
        //关闭所有模式3的模块；
        if(Bus[channel].Model3Count == 199)
            MBusControlType3(channel, 0);

        OS_EVENT_Set(&Bus[channel].EventIdle);
        OS_Delay(5 + channel);
        OS_EVENT_Reset(&Bus[channel].EventIdle);
        //先延时，减缓前面低电平的影响
        CheckLine(channel);
        OS_Delay(5 - channel);

        //检查是否需要进入多探测器联动报警模式，如果是，就查看检测值和平均值
        CheckMultAlarm(channel);

        switch(Bus[channel].Cmd)
        {
        case CMD_BUS_PATROL:
            MBusBusPatrol(channel);   //总线巡检
            break;
        case CMD_BUS_SET_LED:
            if(MBusSetSensorLed(Bus[channel].LedAddr, Bus[channel].LedData, channel))
            {
                SendAnswer(1, CMD_BUS_SET_LED);
            }
            else
            {
                SendAnswer(0, CMD_BUS_SET_LED);
            }
            Bus[channel].Cmd = CMD_BUS_PATROL;
            break;
        case CMD_BUS_SET_PROG:  //20201031  发送应急电源的编程数据，
            if(MBusSetSensorProg(Bus[channel].SpyAddr, Bus[channel].SpyBuff, channel))
            {
                SendAnswer(1, CMD_BUS_SET_PROG);
            }
            else
            {
                SendAnswer(0, CMD_BUS_SET_PROG);
            }
            Bus[channel].Cmd = CMD_BUS_PATROL;
            break;
        case CMD_BUS_QUERY_HISTORY:
            if(MBusQuerySensorHistory(channel, Bus[channel].SpyAddr, Bus[channel].SpyBuff))
            {
                for(i = 0; i < 4; i++)
                {
                    buff[i] = Bus[channel].ReceiveBuff[i];
                }
                SendBusCmd(CMD_BUS_QUERY_HISTORY, buff, 4);
            }
            else
            {
                SendAnswer(0, CMD_BUS_QUERY_HISTORY);
            }
            Bus[channel].Cmd = CMD_BUS_PATROL;
            break;
        case CMD_BUS_ASK_VALUE:
            MBusQueryValue(channel, Bus[channel].SpyAddr);
            Bus[channel].Cmd = CMD_BUS_PATROL;
            break;
        case CMD_BUS_LOGIN:
            Bus[channel].Login = 1;
            MBusRecordBusDevice(channel);
            Bus[channel].Login = 0;
            System.IsLogin = 0;
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_SET_ADDR:
            if(MBusSetOneAddress(channel, Bus[channel].SpyAddr) == OK)
            {
                SendAnswer(1, CMD_BUS_SET_ADDR);
            }
            else
            {
                SendAnswer(0, CMD_BUS_SET_ADDR);
            }
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_BROADCAST_SOUND_LIGHT:
            MBusControlSoundLight(channel, Bus[channel].ActData);
            SendAnswer(1, CMD_BUS_ACT_ADDR);
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_ACT_ADDR:
            if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].Isolate == TRAIT_ISOLATE)
            {
                SendAnswer(RESULT_ISOLATE, CMD_BUS_ACT_ADDR);
            }
//            else if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].bFault)
            //20240815增加，品牌错误的也不启动
            else if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].bFault || SensorAttribute[channel][Bus[channel].ActAddr - 1 ].bBrandError)

            {
                SendAnswer(0, CMD_BUS_ACT_ADDR);
            }
            else
            {
                if((SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OUTPUT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INOUTPUT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SOUND_LIGHT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OPEN)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_BI_OPEN)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_CO_GATEWAY)//20230527
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_DIRECT_MODULE)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SHUT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT_D)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_FLOODLIGHT)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR_D)
                        || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_EPS))
                {
                    if(MBusControlModuleByAddress(channel, Bus[channel].ActAddr, Bus[channel].ActData) == OK)
                    {
                        SendAnswer(1, CMD_BUS_ACT_ADDR);
                        if(Bus[channel].ActData)
                        {
                            if(SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType == TYPE_BI_OPEN)
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 1);
//                                    NeatenAlarmInfo(channel|(1<<5),Bus[channel].ActAddr,0,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 1, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 1);
                            }
                            else if((SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType <= TYPE_INDICATOR_FLOOR_D))
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 1);
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 1);
                            }
                        }
                        else
                        {
                            if(SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType == TYPE_BI_OPEN)
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 0);
                                NeatenAlarmInfo(channel | (1 << 5), Bus[channel].ActAddr, 0, 1, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 0);
                            }
                            else if((SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType <= TYPE_INDICATOR_FLOOR_D))
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 0);
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_ACT, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 0);
                            }
                        }
                        if(SensorAttribute[channel][Bus[channel].ActAddr - 1].bDelay)
                        {
                            SensorAttribute[channel][Bus[channel].ActAddr - 1].bDelay = 0;
                            NeatenAlarmInfo(channel, Bus[channel].ActAddr, 0, 0, ALARM_DELAY, SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType, 0);
                        }
                    }
                    else
                    {
                        SendAnswer(0, CMD_BUS_ACT_ADDR);
                    }
                }
                else
                {
                    SendAnswer(RESULT_TYPE_ERR, CMD_BUS_ACT_ADDR);
                }
            }
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;

        case CMD_BUS_LINKAGE://20201218 add

            if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].Isolate == TRAIT_ISOLATE)
            {
                SendAnswer(RESULT_ISOLATE, CMD_BUS_ACT_ADDR);
            }
            //20240815增加，品牌错误的也不启动
            else if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].bFault || SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].bBrandError)
            {
                SendAnswer(0, CMD_BUS_ACT_ADDR);
            }
            else
            {
                if((SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
                        || (SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_EPS))
                {
                    if(MBusControlUnit(channel, Bus[channel].SpyAddr, Bus[channel].SpyBuff) == OK)
                    {
                        SendAnswer(1, CMD_BUS_ACT_ADDR);
                    }
                    else
                    {
                        SendAnswer(0, CMD_BUS_ACT_ADDR);
                    }
                }
                else
                {
                    SendAnswer(RESULT_TYPE_ERR, CMD_BUS_ACT_ADDR);
                }
            }
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_RESET:
            MBusResetAllSensor(channel, Bus[channel].SpyBuff[0]);
            memset(&Bus[channel], 0, sizeof(struct BusStr) - 1000);
            MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20200117
            while(0 == System.bConfigOk)
            {
                OS_Delay(20);
                MBusCommunionCommand(0, buff, CMD_BUSM_PATROL, channel);  //准备数据
            }
            MBusInit(channel);
            //20241108 修改，增加，保证软件复位时，也能复位这些设备
            //启动所有模式3的模块；
            MBusControlType3(channel, 1);
            Bus[channel].Model3Count = 0;


            Bus[channel].LoopErrCnt = 0;
            Bus[channel].OverLoadCnt = 0;
            Bus[channel].InitOver = 0x55;//20201224
            OS_Delay(50);
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_MUTE:
            MBusMuteAllSensor(channel, Bus[channel].SpyBuff[0]);
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_INTERVAL:
            MBusInterval(channel, Bus[channel].SoundOn);
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_LEARN:
            MBusLearnSelf(channel, Bus[channel].SpyBuff[0]);         //判断是否计算平均值
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        case CMD_BUS_SYNC_TIME_BASE:
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;


        case CMD_BUS_ADJUST:
            MBusAdjustSensor(channel, Bus[channel].SpyBuff[0]);
            Bus[channel].Cmd = CMD_BUS_PATROL ;
            break;
        default:
            MBusBusPatrol(channel);   //总线巡检
            break;
        }
        if(Bus[channel].bAutoBak != System.bAuto)
        {
            Bus[channel].bAutoBak = System.bAuto;
            if(System.bAuto)
            {
                alarm.Stru.AlarmType = 250;
                alarm.Stru.SensorType = 250;
                alarm.Stru.DeviceType = 250;
                alarm.Stru.Address = 1;
                alarm.Stru.Channel = channel;
                MBusLinkageAutoAct(alarm, channel, 1);
            }
        }
        MBusDealwithModuleDelay(channel);
    }
}
void GasControlHandle(void);

void Bus0Task(void)
{
    BusTask(0);
}
void Bus1Task(void)
{
    BusTask(1);
}
void Bus2Task(void)
{
    BusTask(2);
}
void Bus3Task(void)
{
    BusTask(3);
}




uint8 MsOver(uint16 ms, uint16 len)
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
    uint16 i;
    uint16 crc;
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
        for(i = 0; i < 20; i++) //20211102
        {
            System.DisplayNote[i] = data[i + 1];
        }

        crc	= GetCRC(System.DisplayNote, 20);
        System.DisplayNote[20] = crc % 256; //20211112
    }
    OS_EVENT_Set(&System.EventDisplayRecOk);//20190310
}

uint8 AlarmRepeat(union un_alarm alarm)
{
    uint16 i, j;
    uint8 repeat;//,err;

    for(i = 0; i < System.ShareLinkTail; i++)
    {
        repeat = 1;
        for(j = 0; j < 8; j++)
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
extern void MBusAutoLedAct(union un_alarm alarm, uint8 channel);
extern void MBusHydrantLedAct(union un_alarm alarm, uint8 channel);

//接收主机发来的数据，设置本地的报警缓冲区，采用环形队列方式，包括增加和减少
void SetAlarmData(uint8 data[])
{
    uint16 i;
    uint16 j;
    union un_alarm alarm;
    for(i = 0; i < 16; i++) //20210911
    {
        alarm.Array[i] = data[i + 1]; //System.BusRecBuff[i + 4];
    }
		//主机发来的联动按键，是一次性，报警类型0xff，地址和回路都为0
		//类似执行一次手动转到自动，全部检查
		if(alarm.Stru.AlarmType == 0xff && alarm.Stru.Channel ==0 && alarm.Stru.Address ==0)
		{
			  for(uint8 m=0;m<LOOP_MAX;m++)
			  {
                alarm.Stru.AlarmType = 250;
                alarm.Stru.SensorType = 250;
                alarm.Stru.DeviceType = 250;
                alarm.Stru.Address = 1;
                alarm.Stru.Channel = m;
                MBusLinkageAutoAct(alarm, m, 1);		
				}
			
			
		}
		
		
		
    //火警、监管、启动、反馈等可以参与联动
    if((ALARM_FIRE == alarm.Stru.AlarmType) || (ALARM_SUPERVISE == alarm.Stru.AlarmType) || (ALARM_FEEDBACK == (alarm.Stru.AlarmType & 0x7f)) || (ALARM_ACT == (alarm.Stru.AlarmType & 0x7f))) //火警或监管
    {
        //设置消火栓动作灯
        if(ALARM_FEEDBACK == (alarm.Stru.AlarmType & 0x7f))
        {
            for(int m = 0; m < LOOP_MAX; m++)
            {
                MBusHydrantLedAct(alarm, m);
            }

        }
        else if(ALARM_ACT == (alarm.Stru.AlarmType & 0x7f) && (alarm.Stru.SensorType == TYPE_AUTO))
        {
            MBusAutoLedAct(alarm, 0);
        }
        if(AlarmRepeat(alarm))//move to here20221013
        {
            //判断是否重复的报警数据
            return;
        }
        if(alarm.Stru.AlarmType & 0x80)//减少
        {
            for(i = 0; i < System.ShareLinkTail; i++)
            {
                if(System.ShareLinkBuff[i].Stru.AlarmType == (alarm.Stru.AlarmType & 0x7f))
                {
                    if((System.ShareLinkBuff[i].Stru.Channel == alarm.Stru.Channel) &&
                            (System.ShareLinkBuff[i].Stru.Address == alarm.Stru.Address) &&
                            (System.ShareLinkBuff[i].Stru.Controller == alarm.Stru.Controller) && (System.ShareLinkBuff[i].Stru.FireZone == alarm.Stru.FireZone))
                    {
                        for(j = i; j < System.ShareLinkTail; j++)
                        {
                            System.ShareLinkBuff[j] = System.ShareLinkBuff[j + 1];  //20170313
                        }
                        //此处为何没有减少ShareLinkTail，如果有反馈在最后一个，等于没有减少
                        return ;
                    }
                }
            }
        }

        for(i = 0; i < 16; i++)
        {
            System.ShareLinkBuff[System.ShareLinkTail].Array[i] =  alarm.Array[i];
        }
        //实际上是使用所有的数据，当前最新的SHARE_LINK_MAX个数据，因为在所有的使用环节，是全部使用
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
            for(int m = 0; m < LOOP_MAX; m++)
            {
                MBusLinkageAutoAct(alarm, m, 1);
            }
        }
    }
}


void SendAnswer(uint8 result, uint8 cmd)
{
    uint16_t verify;
    uint8 buff[50];
    buff[0] = 0xf5;
    buff[1] = 8;
    buff[2] = System.BusAddress + 1;
    buff[3] = 250;
    buff[4] = result;
    buff[5] = cmd;
    verify = GetCRC(buff, 6);
    buff[6] = verify % 256;
    buff[7] = verify / 256;
    UartSendString(buff, 8);
}



// ********************************************************************
// *  创建日期：    2017年03月16日
// *  函数功能：    禁止控制器的操作权限。
// *  修改日期：    2017年03月16日
// *  输入参数：    地址，命令，数据
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void SendBusCmd(uint8 cmd, uint8 dat[], uint8 len)
{
    uint8_t buff[50];
    uint16_t crc;
//    System.BusRecOver = 0;
//    System.BusRecCount = 0;
//    System.BusCmd = cmd;
    uint8 i;
    buff[0] = 0xf5;
    buff[1] = len + 6;
    buff[2] = System.BusAddress + 1;
    buff[3] = cmd;; //2017
    for(i = 0; i < len; i++)
    {
        buff[4 + i] = dat[i];
    }
    crc = GetCRC(buff, 4 + len);
    buff[4 + len] = crc % 256;
    buff[5 + len] = crc / 256;
    buff[6 + len] = 0;
    UartSendString(buff, len + 6);
    OS_EVENT_Reset(&System.EventSerialRecOk);

}
//巡检的返回，发送给主板
void PatrolReturn(void)
{
    uint8 i;
//	uint8 j;
    uint8 buff[50];
    if(0 == System.bConfigOk)
    {
        buff[0] = 0;
        SendBusCmd(CMD_BUS_ASK_CONFIG, buff, 1);
    }
    else if(System.AlarmTail != System.AlarmHead)     //如果有数据要发送
    {
        if(System.AlarmHead >= ALARM_BUFF_MAX)
        {
            System.AlarmHead = 0;
            return;
        }
        for(i = 0; i < 16; i++) //20210910
        {
            buff[i] = System.AlarmBuff[System.AlarmHead].Array[i];
        }
        SendBusCmd(CMD_BUS_SEND_ALARM, buff, 16);
        if(0 == OS_EVENT_WaitTimed(&System.EventSerialRecOk, 50))
        {
            if((System.BusRecBuff[3] == 250) && (System.BusRecBuff[4] == 1) && (System.BusRecBuff[5] == CMD_BUS_SEND_ALARM))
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

        for(i = 0; i < 16; i++)
        {
            buff[i] = System.DisplayBuff[i];
        }
        SendBusCmd(CMD_BUS_ASK_ALARM, buff, 16);
    }
    else
    {
        SendAnswer(1, CMD_BUS_PATROL);
    }

}


en_result_t EraseOneSector(uint32_t u32StartAddr)
{
    en_result_t res = Ok;

    /* Unlock EFM. */
    EFM_Unlock();

    /* Enable flash. */
    EFM_FlashCmd(Enable);
    /* Wait flash ready. */
    while(Set != EFM_GetFlagStatus(EFM_FLAG_RDY))
    {
        ;
    }
    /* Erase sector */
    EFM_SectorErase(u32StartAddr);
    /* Lock EFM. */
    EFM_Lock();

    return res;
}
en_result_t WriteFourByte(uint32_t u32StartAddr, uint32_t u32Buff)
{
    en_result_t res = Ok;

    /* Unlock EFM. */
    EFM_Unlock();

    /* Enable flash. */
    EFM_FlashCmd(Enable);
    /* Wait flash ready. */
    while(Set != EFM_GetFlagStatus(EFM_FLAG_RDY))
    {
        ;
    }
    /* Erase sector 62. */
    EFM_SectorErase(u32StartAddr);
    res = EFM_SingleProgram(u32StartAddr, u32Buff);
    /* Lock EFM. */
    EFM_Lock();
    return res;
}
uint32_t ReadFlashData(uint32_t addr)
{
    return (*(uint32_t*)addr);
}


en_result_t ReadId(uint32_t addr, uint8_t* buff) //20230824
{
    en_result_t res = Ok;
    uint32_t dat;

    dat = *(uint32_t*)addr;
    buff[0] = dat & 0xff;
    buff[1] = (dat & 0xff00) >> 8;
    buff[2] = (dat & 0xff0000) >> 16;
    buff[3] = (dat & 0xff000000) >> 24;


    dat = *(uint32_t*)(addr + 4);
    buff[4] = dat & 0xff;
    buff[5] = (dat & 0xff00) >> 8;
    buff[6] = (dat & 0xff0000) >> 16;
    buff[7] = (dat & 0xff000000) >> 24;

    dat = *(uint32_t*)(addr + 8);
    buff[8] = dat & 0xff;
    buff[9] = (dat & 0xff00) >> 8;
    buff[10] = (dat & 0xff0000) >> 16;
    buff[11] = (dat & 0xff000000) >> 24;

    return res;
}
extern void MBusAdjustSensor(uint8 channel, uint8 data);

//处理发来的总线命令
void MBusDealwithBusCmd(uint8 data[])
{
    //union un_alarm alarm;
    uint8 j;
    uint16 i;
    uint8 channel;
    uint8 addr;
    uint8 sensorType;
    uint8 mode;//20221026
    uint16 block;

    uint8 buff[50];
//    uint16 verify;
//    uint8 result;
    System.BusRecCnt = 0;
    switch(data[0])
    {
    case CMD_BUS_PATROL:         //
        System.Time.Buff[0] = data[2];
        System.Time.Buff[1] = data[3];
        System.Time.Buff[2] = data[4];
        System.Time.Buff[3] = data[5];
        PatrolReturn();// 发送巡检报警信息
        break;
    case CMD_BUS_ASK_ALARM:         //
        SendAnswer(1, CMD_BUS_ASK_ALARM); //20180930
        SetDisplayData(data);
        break;
    case CMD_BUS_BROADCAST_ALARM:
        SendAnswer(1, CMD_BUS_BROADCAST_ALARM);
        if(System.bConfigOk)
        {
            SetAlarmData(data);
        }
        break;
    case CMD_BUS_ASK_VERSION:
        buff[0] = System.ActualVersion;
        SendBusCmd(CMD_BUS_ASK_VERSION, buff, 1);
        break;
    case CMD_BUS_CONFIG:    //broadcast
        if(data[1] & 0x01) //手自动
        {
            System.bAuto = 1;
        }
        else
        {
            System.bAuto = 0;
        }
        if(data[1] & 0x02) //声光自动
        {
            System.bSoundAuto = 1;
        }
        else
        {
            System.bSoundAuto = 0;
        }
        if(data[1] & 0x04) //
        {
            System.bUnProgramCheck = 1;
        }
        else
        {
            System.bUnProgramCheck = 0;
        }
        if(data[1] & 0x08) //
        {
            System.bZhengYa = 1;
        }
        else
        {
            System.bZhengYa = 0;
        }

        System.Protocol = (data[1] >> 4) & 0x07;


        SendAnswer(1, CMD_BUS_CONFIG);
        System.CloseGate = data[2];
        System.SmokeGate = data[3];
        System.TempGate = data[4];
        System.Trait = data[5];
        System.Sensitive = (data[5] >> 6);
//				        System.Sensitive = (data[5] >> 6) * 1000 + 1200;
        System.bNetMode = (data[5] >> 2) & 0x03; //20220706
        System.OverSecond = data[6];
        if(System.OverSecond > 120)
        {
            System.OverSecond = 90;
        }
        for(int i = 0; i < LOOP_MAX; i++)
        {
            Bus[i].Capacity = data[7 + i];
        }

//       System.MethaneGate = data[9];
        System.bConfigOk = 1;
        break;
    case CMD_BUS_ASK_TYPE:
        buff[0] = System.Type;		//20210903
        SendBusCmd(CMD_BUS_ASK_TYPE, buff, 1);
        break;
    case CMD_BUS_RESET:

        for(int i = 0; i < LOOP_MAX; i++)
        {
            ResetStatus[i] = 0x55;
            Bus[i].SpyBuff[0] = data[1 + i]; //20230920
            Bus[i].Cmd = CMD_BUS_RESET ;
        }
        System.bConfigOk = 0;//20230201
        OS_Delay(150);  //20230201
        SystemDataInit();
        System.ActualVersion = VISION;//20211021
        System.BusAddress = MBusGetAddr();
        System.Type = MBusGetType();
        System.Brand = BRAND;//(System.Id[0]>>3);
        System.OverSecond = 90;
//            BusDataInit();

        for(int i = 0; i < LOOP_MAX; i++)
        {
            FaultRedisplay(i);
        }

        break;
    case CMD_BUS_HARD_RESET:
        for(int i = 0; i < LOOP_MAX; i++)
        {
            ResetStatus[i] = 0x55;
            Bus[i].SpyBuff[0] = data[1 + i]; //20230920
            Bus[i].Cmd = CMD_BUS_RESET ;
        }

        OS_Delay(100);//20190612
        NVIC_SystemReset();
        break;
    case CMD_BUS_ASK_ID:

        ReadId(0x0001D000, buff);                   //20230824
        SendBusCmd(CMD_BUS_ASK_ID, buff, 12);       //20210908 5->6   20230824 6=>12
        break;
    case CMD_BUS_ISOLATE:
        if(data[1] > LOOP_MAX)
        {
            SendAnswer(0, CMD_BUS_ISOLATE);
            return;
        }
        if((data[2] > ADDR_MAX) || (data[2] == 0))
        {
            SendAnswer(0, CMD_BUS_ISOLATE);
            return;
        }
        SensorAttribute[data[1]][data[2] - 1].Isolate = data[3] & 0x03;
        SendAnswer(1, CMD_BUS_ISOLATE);
        break;
    case CMD_BUS_ASK_STATUS:
        buff[0] = System.ActualVersion;
        SendBusCmd(CMD_BUS_ASK_STATUS, buff, 1);
        break;
    case CMD_BUS_ASK_VALUE:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            buff[0] = 0;
            buff[1] = 0;
            buff[2] = 0;
            Bus[channel].Cmd = CMD_BUS_ASK_VALUE;
            Bus[channel].SpyAddr = addr;
            SendBusCmd(CMD_BUS_ASK_VALUE, buff, 8);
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
            SendBusCmd(CMD_BUS_ASK_VALUE, buff, 8);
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
        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_INTERFACE)//20230321 add
        {
            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Module.Value1;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Module.Value2;
        }
        else if((SensorAttribute[channel][addr - 1].SensorType >= TYPE_CREEPAGE) && (SensorAttribute[channel][addr - 1].SensorType <= TYPE_COMPLEX))
        {

            buff[0] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] & 0x7fff) % 256;
            buff[1] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] & 0x7fff) / 256;
            buff[2] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] & 0x7fff) % 256;
            buff[3] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] & 0x7fff) / 256;
            buff[4] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2] & 0x7fff) % 256;
            buff[5] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2] & 0x7fff) / 256;
            buff[6] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3] & 0x7fff) % 256;
            buff[7] = (SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3] & 0x7fff) / 256;

        }
        else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_METHANE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_CO))
        {

            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 % 256;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 / 256;
            buff[2] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value2 % 256;
            buff[3] = SensorAttribute[channel][addr - 1].Sensor.Methane.Value2 / 256;
            buff[4] = SensorAttribute[channel][addr - 1].Gate8;
            buff[5] = 0;
            buff[6] = 0;
            buff[7] = 0;

        }
        else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VOLTAGE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VA))
        {

            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] % 256;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] / 256;
            buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] % 256;
            buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] / 256;
            buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] % 256;
            buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] / 256;
            buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] % 256;
            buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] / 256;

            buff[8] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] % 256;
            buff[9] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] / 256;
            buff[10] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[5] % 256;
            buff[11] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[5] / 256;
            buff[12] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] % 256;
            buff[13] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] / 256;

            buff[14] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] % 256;
            buff[15] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] / 256;
            buff[16] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] % 256;
            buff[17] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] / 256;

        }
        else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VOLTAGE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_CURRENT) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VA))
        {

            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] % 256;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] / 256;
            buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] % 256;
            buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] / 256;
            buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] % 256;
            buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] / 256;
            buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] % 256;
            buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] / 256;
            buff[8] = 0;
            buff[9] = 0;
            buff[10] = 0;
            buff[11] = 0;

        }
        else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_BI_CLOSE ) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_CLOSE ))
        {
            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Module.Value1;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Module.Value2;
        }
        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
        {

            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] % 256;
            buff[1] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] / 256;
            buff[2] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] % 256;
            buff[3] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] / 256;
            buff[4] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] % 256;
            buff[5] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] / 256;
            buff[6] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] % 256;
            buff[7] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] / 256;
            buff[8] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] % 256;
            buff[9] = SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] / 256;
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
        //20240428  把长度改为18，满足三相电压电流要求，原来是12
        SendBusCmd(CMD_BUS_ASK_VALUE, buff, 18);
        break;

    case CMD_BUS_GET_CURRENT:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            buff[0] = 0;
            buff[1] = 0;
            buff[2] = 0;
            Bus[channel].Cmd = CMD_BUS_GET_CURRENT;
            Bus[channel].SpyAddr = addr;
            SendBusCmd(CMD_BUS_ASK_VALUE, buff, 8);
            return;
        }
        for(int i = 0; i < LOOP_MAX; i++)
        {
            buff[0 + i * 4] = LineStatus.m_EndHighCurrent[i] % 256;
            buff[1 + i * 4] = LineStatus.m_EndHighCurrent[i] / 256;
            buff[2 + i * 4] = LineStatus.m_EndLowCurrent[i] % 256;
            buff[3 + i * 4] = LineStatus.m_EndLowCurrent[i] / 256;
        }
        Bus[channel].Cmd = CMD_BUS_GET_CURRENT;
        Bus[channel].SpyAddr = addr;
        SendBusCmd(CMD_BUS_GET_CURRENT, buff, 16);
        break;

    case CMD_BUS_SYNC_TIME_BASE:
        System.SynTimer = 0;
        for(int i = LOOP_MAX; i >= 1; i--)
        {
            System.SynTimer *= 256;
            System.SynTimer += data[i];
        }
        System.MsCount = System.SynTimer / 1000;
        M4_TMR02->CNTBR = System.SynTimer % 1000;


        break;

    case CMD_BUS_LOGIN:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            channel = 1;
        }
        Bus[channel].Login = 1;
        Bus[channel].RecordCountBak = 0;
        Bus[channel].RecordCount = 0;
        Bus[channel].Cmd = CMD_BUS_LOGIN ;
        SendAnswer(1, CMD_BUS_LOGIN);
        for(i = 0; i < ADDR_MAX; i++)
        {
            SensorRecord[i].IdArray[0] = 0;
        }
        System.IsLogin = 1;
        break;
    case CMD_BUS_LOGIN_ESC:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            channel = 1;
        }
        Bus[channel].RecordCountBak = 0;
        Bus[channel].RecordCount = 0;
        Bus[channel].Login = 0;
        Bus[channel].Cmd = CMD_BUS_LOGIN_ESC ;
        SendAnswer(1, CMD_BUS_LOGIN_ESC);
        System.IsLogin = 0;

        break;

    case CMD_BUS_RETURN_ID:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            return;
        }
        addr = data[2];      //1-250
        if(addr >= ADDR_MAX )
        {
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
                for(i = 0; i < 6; i++)
                {
                    buff[i] = SensorRecord[addr].IdArray[i];
                }
                buff[6] = SensorRecord[addr].Address;
            }
            SendBusCmd(CMD_BUS_RETURN_ID, buff, 7); //20210910 6->7
        }
        break;
    case CMD_BUS_SET_ADDR:
        channel = data[1];
        if(channel >= LOOP_MAX)
        {
            return;
        }
        CopyString(Bus[channel % LOOP_MAX].SensorID, &data[2], MAX_NUM_LENGTH + 1);
        Bus[channel % LOOP_MAX].SpyAddr = data[8]; //7->8   20210913
        Bus[channel % LOOP_MAX].Cmd = CMD_BUS_SET_ADDR;
        break;
    case CMD_BUS_LEARN:
        SendAnswer(1, CMD_BUS_LEARN);
        for(int i = 0; i < LOOP_MAX; i++)
        {
            Bus[i].SpyBuff[0] = data[1 + i]; //20230920
            Bus[i].Cmd = CMD_BUS_LEARN ;   //20181021
        }
        break;

    case CMD_BUS_ADJUST:
        SendAnswer(1, CMD_BUS_ADJUST);

        for(int i = 0; i < LOOP_MAX; i++)
        {
            Bus[i].SpyBuff[0] = data[1 + i]; //20230920
            Bus[i].Cmd = CMD_BUS_ADJUST ;   //20181021
        }
        break;


    case CMD_BUS_SET_ID:
        //改为发送主机的ID
//        if(data[1] == 96)//回回路板
//        {
        System.Id[0] = data[1];
        System.Id[1] = data[2];
        System.Id[2] = data[3];
        System.Id[3] = data[4];
        System.Id[4] = data[5];
        System.Id[5] = data[6];//20210918
        //
        for(int j = 0; j < LOOP_MAX; j++)
            Bus[j].NeedCheckBrand = 1;

        SendAnswer(1, CMD_BUS_SET_ID);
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
        if((data[1] > 40) && (data[1] < 1))
        {
            return;
        }
        Bus[0].SpyAddr = data[1];
        for(i = 0; i < 9; i++)
        {
            Bus[0].SpyBuff[i] = data[2 + i];
        }
        Bus[0].Cmd = CMD_BUS_SET_PROG;
        break;
    case CMD_BUS_RETURN_PROG://202010
        if((data[1] > 40) && (data[1] < 1))
        {
            return;
        }
        Bus[0].SpyAddr = data[1];
        for(i = 0; i < 2; i++)
        {
            Bus[0].SpyBuff[i] = data[2 + i];
        }
        Bus[0].Cmd = CMD_BUS_RETURN_PROG;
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


        for(int i = 0; i < LOOP_MAX; i++)
        {
            Bus[i].SpyBuff[0] = data[1 + i]; //20230920
            Bus[i].Cmd = CMD_BUS_MUTE ;   //20181021
        }

        SendAnswer(1, CMD_BUS_MUTE);
        break;
    case CMD_BUS_INTERVAL:

        for(int i = 0; i < LOOP_MAX; i++)
        {
            Bus[i].SoundOn = data[1];//20230920
            Bus[i].Cmd = CMD_BUS_INTERVAL ;   //20181021
        }
        SendAnswer(1, CMD_BUS_INTERVAL);
        break;

    case CMD_BUS_BROADCAST_SOUND_LIGHT:
        if(data[1] == 0 || data[1] == 1)
        {
            for(int i = 0; i < LOOP_MAX; i++)
            {
                Bus[i].ActData = data[1];//20230920
                Bus[i].Cmd = CMD_BUS_BROADCAST_SOUND_LIGHT ;   //20181021
            }
        }
        break;

    case CMD_BUS_ACT_ADDR:
        if((data[1] > 0) || (data[5])) //LOOP_MAX)//controller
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
            Bus[0].SpyBuff[3] = data[5];   //保留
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
            Bus[channel].ActData = data[4] & 0x0f; //?1:0;20220508
            Bus[channel].ActAddr = addr;
            Bus[channel].Cmd = CMD_BUS_ACT_ADDR;

        }
        break;
    case CMD_BUS_ACT_BLOCK:
        sensorType = data[1];
        block = data[2] + data[3] * 256;
        if((block == 0) || (block > 64999))
        {
            SendAnswer(0, CMD_BUS_ACT_BLOCK);
            return;
        }

        SendAnswer(1, CMD_BUS_ACT_BLOCK);
        mode = data[4] >> 4;
        if(mode == 1)    //分区联动20221126
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(block == GetFireZone(j, i))
//                    if(block == SensorAttribute[j][i].FireZone)
                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {

                            if((SensorAttribute[j][i].SensorType == sensorType) || ((SensorAttribute[j][i].SensorType > 6) && (sensorType & 0x80) && (SensorAttribute[j][i].Sensor.Module.DeviceType == (sensorType & 0x7f))))
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] & 0x0f;
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if(mode == 2)//栋
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
//                    if(block / 100 == SensorAttribute[j][i].Building)
                    if(block / 100 == GetBuilding(j, i))

                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {
                            if((SensorAttribute[j][i].SensorType == sensorType) || ((SensorAttribute[j][i].SensorType > 6) && (sensorType & 0x80) && (SensorAttribute[j][i].Sensor.Module.DeviceType == (sensorType & 0x7f))))
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] & 0x0f;
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }
                    }
                }
            }

        }
        else if(mode == 3) //单元
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
//                    if((block / 100 == SensorAttribute[j][i].Building) && (block % 10 == SensorAttribute[j][i].Unit))
                    if((block / 100 == GetBuilding(j, i)) && (block % 10 == GetUnit(j, i)))
                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {
                            if((SensorAttribute[j][i].SensorType == sensorType) || ((SensorAttribute[j][i].SensorType > 6) && (sensorType & 0x80) && (SensorAttribute[j][i].Sensor.Module.DeviceType == (sensorType & 0x7f))))
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] & 0x0f;
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if(mode == 4) //层
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
//                    if((data[5] == SensorAttribute[j][i].Building) && (block / 1000 == SensorAttribute[j][i].Unit) && (block % 1000 == SensorAttribute[j][i].Floor))
                    if((data[5] == GetBuilding(j, i)) && (block / 1000 == GetUnit(j, i)) && (block % 1000 == GetFloor(j, i)))
                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {
                            if((SensorAttribute[j][i].SensorType == sensorType) || ((SensorAttribute[j][i].SensorType > 6) && (sensorType & 0x80) && (SensorAttribute[j][i].Sensor.Module.DeviceType == (sensorType & 0x7f))))
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] & 0x0f;
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if(mode == 5) //防烟
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
//									if(block / 100 == SensorAttribute[j][i].SmokeZone)
                    if(block / 100 == GetSmokeZone(j, i))
                    {
                        if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                        {
                            if((SensorAttribute[j][i].SensorType == sensorType) || ((SensorAttribute[j][i].SensorType > 6) && (sensorType & 0x80) && (SensorAttribute[j][i].Sensor.Module.DeviceType == (sensorType & 0x7f))))
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] & 0x0f;
                                Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                                if(++Bus[j].ControlTail > ADDR_MAX)
                                {
                                    Bus[j].ControlTail = 0;
                                }
                            }
                        }
                    }
                }
            }

        }
        break;
    case CMD_BUS_ACT_TYPE:  //20210903 add gas lamp
        sensorType = data[1];
        block = data[2] + data[3] * 256;
        if((block == 0) || (block > 64999))
        {
            SendAnswer(0, CMD_BUS_ACT_BLOCK);
            return;
        }
        if((sensorType != TYPE_PRESS_GATEWAY) && (sensorType != TYPE_INOUTPUT) && (sensorType != TYPE_SOUND_LIGHT) && (sensorType != TYPE_OUTPUT) && (sensorType != TYPE_DIRECT_MODULE) && (sensorType != TYPE_LAMP))
        {
            SendAnswer(0, CMD_BUS_ACT_TYPE);
            return ;
        }
        if(System.Type == TYPE_BUS)
        {
            for(j = 0; j < LOOP_MAX; j++)
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(SensorAttribute[j][i].Isolate == TRAIT_ACTIVE)
                    {
//                        if((sensorType == SensorAttribute[j][i].SensorType) && ((block == SensorAttribute[j][i].FireZone) || (block == SensorAttribute[j][i].TwinZone)))
                        if((sensorType == SensorAttribute[j][i].SensorType) && ((block == GetFireZone(j, i)) || (block == GetTwinZone(j, i))))
                        {
                            SensorAttribute[j][i].Sensor.Module.ControlByte = data[4] ? 1 : 0;
                            Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                            if(++Bus[j].ControlTail > ADDR_MAX)
                            {
                                Bus[j].ControlTail = 0;
                            }
                        }
                    }
                }
            }
        }
        else if(System.Type == TYPE_GAS_MODULE)
        {
            for(i = 0; i < ADDR_MAX; i++)
            {
                if(SensorAttribute[0][i].Isolate == TRAIT_ACTIVE)
                {
                    if(sensorType == SensorAttribute[0][i].SensorType)
                    {
                        SensorAttribute[0][i].Sensor.Module.ControlByte = data[4] ? 1 : 0;
                        Bus[0].ControlBuff[Bus[0].ControlTail] = i + 1;
                        if(++Bus[0].ControlTail > ADDR_MAX)
                        {
                            Bus[0].ControlTail = 0;
                        }
                    }
                }
            }
        }
        else
        {

        }
        SendAnswer(1, CMD_BUS_ACT_TYPE);
        break;


    case CMD_BUS_ENERGENCY:

        if((Bus[0].InitOver == 0x55) && (Bus[1].InitOver == 0x55)) //2020122
        {
            SendAnswer(1, CMD_BUS_ENERGENCY);
        }
        else
        {
            if(0 == System.bConfigOk)
            {
                buff[0] = 0;
                SendBusCmd(CMD_BUS_ASK_CONFIG, buff, 1);
            }
            else
            {
                SendAnswer(0, CMD_BUS_ASK_CONFIG);
            }
            break;
        }
        for(j = 0; j < LOOP_MAX; j++)
        {
            Bus[j].ControlTail = 0;
            Bus[j].ControlHead = 0;//20211115
            for(i = 0; i < ADDR_MAX; i++)
            {
                if((SensorAttribute[j][i].Isolate == TRAIT_ACTIVE) || (SensorAttribute[j][i].Isolate == TRAIT_BAK))
                {
                    if((TYPE_INDICATOR_LIGHT <= SensorAttribute[j][i].SensorType) && (SensorAttribute[j][i].SensorType <= TYPE_INDICATOR_FLOOR_D))
                    {
                        if(SensorAttribute[j][i].SensorType != TYPE_EPS)//20200724
                        {
                            if(data[1])
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = 1;//data[1]&0x03;//20200715
                            }
                            else
                            {
                                SensorAttribute[j][i].Sensor.Module.ControlByte = 0;//data[1]&0x03;//20200715
                            }
                        }
                        else
                        {
                            SensorAttribute[j][i].Sensor.Module.ControlByte = data[1] & 0x0f; //20200715
                        }
                        Bus[j].ControlBuff[Bus[j].ControlTail] = i + 1;
                        if(++Bus[j].ControlTail > ADDR_MAX)
                        {
                            Bus[j].ControlTail = 0;
                        }
                    }
                }
            }
        }

        break;

    case CMD_BUS_ACT_GAS: //20210903
        if(data[1] != TYPE_GAS_MODULE)
        {
            SendAnswer(0, CMD_BUS_ACT_GAS);
            return ;
        }
        else
        {
            j = ~data[3];
            if(j == data[2])
            {
                SendAnswer(1, CMD_BUS_ACT_GAS);
            }
            else if(System.bGasShort)
            {
                SendAnswer(2, CMD_BUS_ACT_GAS); //short
                return ;
            }
            else
            {
                SendAnswer(0, CMD_BUS_ACT_GAS);
                return ;
            }
        }
        if(data[2] & 1)
        {
            if(0 == System.bGasShort)
            {
                //20250219 需要根据具体的口线重新配
//                (M4_PORT->POSRA |= (1 << 8));   //onoff1 set
//                (M4_PORT->POSRA |= (1 << 9));//  onoff2 set

                OS_Delay(5);//15);//20231222
                i = (M4_PORT->PIDRB >> 12) & 0x0F;   //check1 ,check2 ,check3,power
                if(0 == (i & 0x08))
                {
//                    (M4_PORT->PORRA |= (1 << 8));   //onoff1 set
//                    (M4_PORT->PORRA |= (1 << 9));   //  onoff2 set
                    NeatenAlarmInfo(CHANNEL_GAS, 0, 1, 0, ALARM_SHORT, TYPE_GAS_MODULE, 1);
                    System.bGasStartup = 0;
                }
                else
                {
                    NeatenAlarmInfo(CHANNEL_GAS, 1, 0, 0, ALARM_ACT, TYPE_GAS_MODULE, 1);
                    System.bGasStartup = 1;
                }
            }
            System.GasStatusCnt = 0;//20210307 防止反复出现在反馈

            for(i = 0; i < ADDR_MAX; i++)//20210415
            {
                if(SensorAttribute[0][i].Isolate == TRAIT_ACTIVE)
                {
                    if((TYPE_SOUND_LIGHT == SensorAttribute[0][i].SensorType))// &&((block == SensorAttribute[0][i].Block)|| (block == SensorAttribute[0][i].TwinBlock)))
                    {
                        SensorAttribute[0][i].Sensor.Module.ControlByte = 1;
                        Bus[0].ControlBuff[Bus[0].ControlTail] = i + 1;
                        if(++Bus[0].ControlTail > ADDR_MAX)
                        {
                            Bus[0].ControlTail = 0;
                        }
                    }
                }
            }
        }
        else
        {
//            (M4_PORT->PORRA |= (1 << 8));   //onoff1 set
//            (M4_PORT->PORRA |= (1 << 9));//  onoff2 set
            System.GasStatusCnt = 0;//20210307 防止反复出现在反馈
            System.bGasStartup = 0;
            NeatenAlarmInfo(CHANNEL_GAS, 1, 0, 0, ALARM_ACT, TYPE_GAS_MODULE, 0);
            for(i = 0; i < ADDR_MAX; i++)//20210415
            {
                if(SensorAttribute[0][i].Isolate == TRAIT_ACTIVE)
                {
                    if((TYPE_SOUND_LIGHT == SensorAttribute[0][i].SensorType))// &&((block == SensorAttribute[0][i].Block)|| (block == SensorAttribute[0][i].TwinBlock)))
                    {
                        SensorAttribute[0][i].Sensor.Module.ControlByte = 0;
                        Bus[0].ControlBuff[Bus[0].ControlTail] = i + 1;
                        if(++Bus[0].ControlTail > ADDR_MAX)
                        {
                            Bus[0].ControlTail = 0;
                        }
                    }
                }
            }
        }
        break;

    case CMD_BUS_DATA_IN:
        SendAnswer(1, CMD_BUS_DATA_IN);
        if(data[1] < ADDR_MAX)//20210907 20->250
        {
            for(i = 0; i < 16; i++)
            {
                for(j = 0; j < LOOP_MAX; j++)
                {
                    Bus[j].ProgData[data[1]].Array[i] = data[i + 2 + j * 16];
                }
            }
        }
        break;
    case CMD_BUS_DIY_DATA_IN:
        if(data[1] < 64)
        {
            SendAnswer(1, CMD_BUS_DIY_DATA_IN);

        }
        else
        {
            SendAnswer(0, CMD_BUS_DIY_DATA_IN);
        }
        break;
    case CMD_BUS_ANSWER://20220727 应答不需要回复
        break;
    case CMD_BUS_ENTER_BOOTLOADER:
        if(data[1] == 1)
        {   //为 1 进入boot模式
            SendAnswer(1, CMD_BUS_ENTER_BOOTLOADER);
            EraseOneSector(0x0001E000);//擦除以FLASH_ENTER_BOOT_SECTOR_ADRR为起始地址的扇区，并重启，Bootloader程序检测到0xffffffff,进去boot程序
            for(int m = 0; m < LOOP_MAX; m++)
            {
                ResetStatus[m] = 0x55;
            }
            NVIC_SystemReset();
        }
        break;
    default:
        SendAnswer(0, data[0]);
        break;
    }
    OS_EVENT_Reset(&System.EventSerialRecOk);
}


#define GAS_NORMAL_STATUS          0xf5f5
void GasControlHandle(void)
{
    uint8 status = 0;
//	while(1)
//	{
//		OS_Delay(3);
    if(System.Type != TYPE_GAS_MODULE)
    {
        return ;
    }
    status = (M4_PORT->PIDRB >> 12) & 0x0F;   //check1 ,check2 ,check3,power
    if(System.GasStatus == status)
    {
        System.GasStatusCnt++;
    }
    else
    {
        System.GasStatus = status;
        System.GasStatusCnt = 0;
    }
    if(System.GasStatusCnt >= 2)
    {
        if(0 == (System.GasStatus & 0x08))
        {
            System.bGasLoadOk = 1;
        }
    }
    if(System.GasStatusCnt < 1)
    {
        return ;
    }
    else
    {
        System.GasStatusCnt = 3;
    }
    if(System.bGasStartup)
    {
        if(0 == (System.GasStatus & 0x08))
        {
//				if(System.GasMs == GAS_NORMAL_STATUS)
//				{
//					System.GasMs = Timer.SysMsCount;
//				}
//				else
//				{
//					if(MsOver(System.GasMs,3))
//					{
            if(0 == System.bGasShort)
            {
                System.bGasShort = 1;
                (M4_PORT->PORRA |= (1 << 8));   //onoff1 set
                (M4_PORT->PORRA |= (1 << 9));//  onoff2 set
                System.GasStatusCnt = 0;//20210307 防止反复出现在反馈
                System.bGasStartup = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 1, 0, ALARM_SHORT, TYPE_GAS_MODULE, 1);
                NeatenAlarmInfo(CHANNEL_GAS, 1, 0, 0, ALARM_ACT, TYPE_GAS_MODULE, 0);
            }
//					}
//				}
        }
        else
        {
//				System.GasMs = GAS_NORMAL_STATUS;//Timer.SysMsCount;
            if(System.bGasShort)
            {
                System.bGasShort = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 1, 0, ALARM_SHORT, TYPE_GAS_MODULE, 0);
            }
        }

    }
    else
    {
        System.GasMs = GAS_NORMAL_STATUS;
        System.bGasLoadOk = 0;
        status &= 7;
        if(0 == status)   //short
        {
            if(0 == System.bGasShort)
            {
                System.bGasShort = 1;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_SHORT, TYPE_GAS_MODULE, 1);
            }
        }
        else
        {
            if(System.bGasShort)
            {
                System.bGasShort = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_SHORT, TYPE_GAS_MODULE, 0);
            }
        }

        if(7 == status)  //open
        {
            if(!System.bGasBreak)
            {
                System.bGasBreak = 1;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_BREAK, TYPE_GAS_MODULE, 1);
            }
        }
        else
        {
            if(System.bGasBreak)
            {
                System.bGasBreak = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_BREAK, TYPE_GAS_MODULE, 0);
            }
        }
        if(5 == status)//normal
        {
            if(System.bGasShort)
            {
                System.bGasShort = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_FEEDBACK, TYPE_GAS_MODULE, 0);
            }

            if(System.bGasBreak)
            {
                System.bGasBreak = 0;
                NeatenAlarmInfo(CHANNEL_GAS, 0, 0, 0, ALARM_BREAK, TYPE_GAS_MODULE, 0);
            }
        }
    }
//	}
}

extern void MBusDealwithPreFire(void);
extern void MBusCalculateAverage(uint8 channel);
void MainTask(void);
//uint8 testdat;



void MainTask(void)
{
    uint8 secondBak;
    uint16 i;
    uint32 flag = 0;
//    uint8 j;
    uint8 channel;
//    uint8 intervalCount;
    uint8 data[80];
    SystemDataInit();//20231222
    OS_EVENT_Create(&System.EventSerialRecOk);
    OS_EVENT_Create(&System.EventSerialSendOk);
    OS_EVENT_Create(&System.EventDisplayRecOk);



//    InitAllBusBoard();
    System.Version = 0x10;           //送检版本
    System.ActualVersion = VISION;            //实际版本，1.3版本
    System.BusAddress = MBusGetAddr();


    System.Type = MBusGetType();
//	if(ReadId(uint32_t addr,uint8_t* buff))
//	{}
//	System.Id[0] = 1<<3;
    System.Brand = BRAND;// System.Id[0]>>3;//1;//BRAND_SC + (System.Id[0]>>3);
    System.OverSecond = 90;
    System.AlarmTail = 0;
    System.AlarmHead = 0;
    System.FourSensorFireBegin = 0xaa;

    flag = ReadFlashData(0x0001E000);
    if(flag != 0x0f0ff0f0)
    {
        WriteFourByte(0x0001E000, 0x0f0ff0f0);
    }


    EN_10V_OFF();
    for(int i = 0; i < 10000; i++);

    //先把口线全部置低
    for(int i = 0; i < LOOP_MAX; i++)
    {
        MBusOutput(MBUS_LOW, i, System.bNetMode); //20211123
//        MBusOutEnable(ON, i, System.bNetMode); //20211123
    }

    //在低电平状态下先采集初始低端电流
    SampleLowBeginCurrent();


    OS_CREATETASK(&TCBBUS0, "Bus0Task", Bus0Task, 102, StackBus0);
    if(System.Type == TYPE_BUS)//20210913
    {
        OS_CREATETASK(&TCBBUS1, "Bus1Task", Bus1Task, 101, StackBus1);
        OS_CREATETASK(&TCBBUS2, "Bus2Task", Bus2Task, 101, StackBus2);
        OS_CREATETASK(&TCBBUS3, "Bus3Task", Bus3Task, 101, StackBus3);
    }


    //	OS_EVENT_Create(&System.EventSerialRecOk);
//    LED_OFF();
    while(1)
    {
        FeedWatchDog();	 //喂狗
        if(secondBak != Timer.SecondCount)
        {
            secondBak = Timer.SecondCount;
//            MBusDealwithPreFire();
        }
        if(++channel >= LOOP_MAX)
        {
            channel = 0;
        }
//		GasControlHandle();		//20210903
        if(0 == OS_EVENT_WaitTimed(&System.EventSerialRecOk, 5))
        {
            //此处单独判断登录，其他回路板在登录，也知道，如果是其他回路板，则设置System.IsLogin;保持回路板之间同步，登陆的时间窗口加大，巡检的减少
            if((System.BusRecBuff[0] == 0xf5) && (System.BusRecBuff[3] == CMD_BUS_LOGIN || System.BusRecBuff[3] == CMD_BUS_LOGIN_ESC  ))
            {
                if((System.BusRecBuff[1] < MAX_SIO_RECEIVE_LENGTH) && (System.BusRecBuff[1] > 4))
                {
                    if((System.BusRecBuff[System.BusRecBuff[1] - 1] * 256 + System.BusRecBuff[System.BusRecBuff[1] - 2]) == GetCRC(System.BusRecBuff, System.BusRecBuff[1] - 2))
                    {
                        if(System.BusRecBuff[3] == CMD_BUS_LOGIN)
                        {
                            System.IsLogin = 1;
                            System.BeginLoginSec = Timer.SecondCount;
                        }
                        else
                        {
                            System.IsLogin = 0;
                        }
                    }
                }
            }
            //如果长时间都没有登录命令，取消登录，恢复正常状况
            if(SecondOver(System.BeginLoginSec, 240))
            {
                System.IsLogin = 0;
            }

            //广播地址固定为0x55
            if((System.BusRecBuff[0] == 0xf5) && ((System.BusRecBuff[2] == System.BusAddress + 1) || (System.BusRecBuff[2] == 0x55)))
            {
                if(System.BusRecBuff[1] > 0x40)
                    TEST_ON();
                if((System.BusRecBuff[1] < MAX_SIO_RECEIVE_LENGTH) && (System.BusRecBuff[1] > 4))
                {
                    if((System.BusRecBuff[System.BusRecBuff[1] - 1] * 256 + System.BusRecBuff[System.BusRecBuff[1] - 2]) == GetCRC(System.BusRecBuff, System.BusRecBuff[1] - 2))
                    {
                        for(i = 0; i < System.BusRecBuff[1] - 5 ; i++)
                        {
                            data[i] = System.BusRecBuff[i + 3];
                        }
//                        LED_ON();
                        MBusDealwithBusCmd(data);             //处理总线命令
//                        LED_OFF();
                    }
                    else
                    {
//                        LED_ON();

                    }
                }
            }
        }
        GasControlHandle();		//20210903
        InitFourSensor();
        DealFourSensor();

    }
}
void CopyString(uint8 *s, uint8 *s1, uint16 len)
{
    while(len--)
    {
        *s = *s1;
        s++;
        s1++;
    }
    return;
}

void StringCopy(uint8 *s, uint8 *str)
{
    while(*str != '\0')
    {
        *s = *str;
        s++;
        str++;
    }
    return;
}

//处理报警信息，放在缓冲队列里
//
void NeatenAlarmInfo(uint8 channel, uint8 address, uint8 sonAddr, uint8 grandsonAddr, uint8 alarmType, uint8 sensorType, uint8 add)
{
    uint16 i;
    uint8 channelBak;
//    OS_EnterNestableInterrupt();
    OS_EnterRegion();//20240424
    channelBak = channel;
    if(channel == CHANNEL_GAS)
    {
        channel = 0;
    }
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
        System.AlarmBuff[System.AlarmTail].Stru.AlarmType = 0x80 | alarmType;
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
                if((SensorAttribute[channel][address - 1].Sensor.Module.bOutAct) || (SensorAttribute[channel][address - 1].Sensor.Module.bOutAct2)) //20200727 add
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
        if((alarmType == ALARM_FAULT) || (alarmType == ALARM_TYPE_ERR))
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
    System.AlarmBuff[System.AlarmTail].Stru.Controller = 0;//sonAddr;
    System.AlarmBuff[System.AlarmTail].Stru.SonAddr = sonAddr;
    System.AlarmBuff[System.AlarmTail].Stru.GrandsonAddr = grandsonAddr;  //20220220 add

    if((System.Type == TYPE_BUS) && (System.bNetMode == 1) && (sensorType == TYPE_BUS)) //20211202
    {
        System.AlarmBuff[System.AlarmTail].Stru.SensorType = TYPE_NET;
    }
    else
    {
        System.AlarmBuff[System.AlarmTail].Stru.SensorType = sensorType;
    }
    System.AlarmBuff[System.AlarmTail].Stru.Address = address;



    if((sensorType >= TYPE_CREEPAGE) && (sensorType <= TYPE_COMPLEX))    //20180707
    {
        System.AlarmBuff[System.AlarmTail].Stru.Value = SensorAttribute[channel][address - 1].Sensor.Leak.Value[grandsonAddr % 8] & 0x7fff; //20220820 channel change to grandsonaddr
    }
    else if((sensorType == TYPE_METHANE) || (sensorType == TYPE_CO))  //20180707
    {
        System.AlarmBuff[System.AlarmTail].Stru.Value = SensorAttribute[channel][address - 1].Sensor.Methane.Value1;
    }
    else if(sensorType == TYPE_SMOKE)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Value = SensorAttribute[channel][address - 1].Sensor.Smoke.Value1 + SensorAttribute[channel][address - 1].Sensor.Smoke.Value2 * 256; //20231208
    }
    else if(sensorType == TYPE_TEMP)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Value = SensorAttribute[channel][address - 1].Sensor.Temp.ValueOut;
    }
    else if(sensorType == TYPE_PRESSURE)    //20181107
    {
        System.AlarmBuff[System.AlarmTail].Stru.Value = SensorAttribute[channel][address - 1].Sensor.Module.Value1;
    }
    else if(sensorType == TYPE_BUS && alarmType == ALARM_BUS_POSITIVE_LEAK)    //20250215 S+漏电流
    {
        uint16 curr;
        curr = LineStatus.m_EndHighCurrent[channel] > LineStatus.m_EndLowCurrent[channel] ?
               LineStatus.m_EndHighCurrent[channel] - LineStatus.m_EndLowCurrent[channel] :
               LineStatus.m_EndLowCurrent[channel] - LineStatus.m_EndHighCurrent[channel];
        if(curr > 255)
            curr = 255;

        System.AlarmBuff[System.AlarmTail].Stru.Value = curr;
    }
    else if(sensorType == TYPE_BUS && alarmType == ALARM_BUS_NEGATIVE_LEAK)    //20250215 S-漏电流
    {
        uint16 curr;
        curr = LineStatus.m_EndLowCurrent[channel] > LineStatus.m_EndHighCurrent[channel] ?
               LineStatus.m_EndLowCurrent[channel] - LineStatus.m_EndHighCurrent[channel] :
               LineStatus.m_EndHighCurrent[channel] - LineStatus.m_EndLowCurrent[channel];
        if(curr > 255)
            curr = 255;
        System.AlarmBuff[System.AlarmTail].Stru.Value = curr;
    }


    System.AlarmBuff[System.AlarmTail].Stru.FireZone = GetFireZone(channel, address - 1) ;
    System.AlarmBuff[System.AlarmTail].Stru.SmokeZone = GetSmokeZone(channel, address - 1);
    System.AlarmBuff[System.AlarmTail].Stru.Building =  GetBuilding(channel, address - 1);
    System.AlarmBuff[System.AlarmTail].Stru.Unit = GetUnit(channel, address - 1);
    System.AlarmBuff[System.AlarmTail].Stru.Floor = GetFloor(channel, address - 1);
//		System.AlarmBuff[System.AlarmTail].Stru.FireZone = SensorAttribute[channel][address - 1].FireZone ;

    if(System.Type == TYPE_GAS_MODULE)//202109
    {
        if(channelBak < 2)//202111202
        {
            channelBak += CHANNEL_GAS;
        }
        System.AlarmBuff[System.AlarmTail].Stru.Channel = channelBak + System.BusAddress;
    }
    else
    {
        System.AlarmBuff[System.AlarmTail].Stru.Channel = channelBak + System.BusAddress * 2;
    }

    if((sensorType == TYPE_INOUTPUT) || (sensorType == TYPE_OUTPUT) || (sensorType == TYPE_DIRECT_MODULE))
    {
        System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
    }
    else if(sensorType == TYPE_INPUT)
    {
        System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
        if(System.Type == TYPE_GAS_MODULE)
        {
            if((alarmType == ALARM_FEEDBACK) && (SensorAttribute[channel][address - 1].Sensor.Module.DeviceType == 12)) //20211025
            {
                for(i = 0; i < ADDR_MAX; i++)
                {
                    if(SensorAttribute[0][i].Isolate == TRAIT_ACTIVE)
                    {
                        if(TYPE_LAMP == SensorAttribute[0][i].SensorType)
                        {
                            SensorAttribute[0][i].Sensor.Module.ControlByte = add;
                            Bus[0].ControlBuff[Bus[0].ControlTail] = i + 1;
                            if(++Bus[0].ControlTail > ADDR_MAX)
                            {
                                Bus[0].ControlTail = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    else if(sensorType == TYPE_INTERFACE)
    {
        System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Sensor.Module.DeviceType;
    }
    else if(sensorType == TYPE_GAS_MODULE)
    {
        if((alarmType == ALARM_FEEDBACK) || (alarmType == ALARM_ACT)) //20210317  增加气体模块动作时灯亮
        {
            for(i = 0; i < ADDR_MAX; i++)
            {
                if(SensorAttribute[0][i].Isolate == TRAIT_ACTIVE)
                {
                    if(TYPE_LAMP == SensorAttribute[0][i].SensorType)
                    {
                        SensorAttribute[0][i].Sensor.Module.ControlByte = add;
                        Bus[0].ControlBuff[Bus[0].ControlTail] = i + 1;
                        if(++Bus[0].ControlTail > ADDR_MAX)
                        {
                            Bus[0].ControlTail = 0;
                        }
                    }
                }
            }
        }
    }
    else
    {
        System.AlarmBuff[System.AlarmTail].Stru.DeviceType = SensorAttribute[channel][address - 1].Status;
    }
    if(++System.AlarmTail >= ALARM_BUFF_MAX)
    {
        System.AlarmTail = 0;
    }
//    OS_LeaveNestableInterrupt();
    OS_LeaveRegion();//20230424
}

/**
 *******************************************************************************
 ** \brief  Main function of project
 **
 ** \param  None
 **
 ** \retval int32_t return value, if needed
 **
 ******************************************************0.************************/
int32_t main(void)

{
    SCB->VTOR = 0x00020000;//20230805
    ClkInit();

    PortInit();
    OS_Init();    // Initialize embOS
    OS_InitHW();  // Initialize required hardware

    LED_ON();


    BspInit();//初始化中断等
    LED_OFF();
    OS_TASK_CREATE(&TCBMAIN, "MainTask",  100, MainTask, StackMain);
    OS_Start();   // Start embOS
}

/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
