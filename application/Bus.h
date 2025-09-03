#ifndef BUS_H
#define  BUS_H

typedef unsigned          char uint8;
typedef unsigned short    int  uint16;
typedef unsigned          int  uint32;
typedef unsigned       __int64 uint64;
typedef signed          char int8;
typedef signed short    int  int16;
typedef signed          int  int32;
typedef signed       __int64 int64;

#include "RTOS.h"
#include "bsp_adc.h"

#define CHANNEL_GAS            25//25-28为气体分区
#define  ADDR_MAX              250
#define  LOOP_MAX              4
#define  NET_ADDR_MAX          40

#define ENERGY_MAX             100//250     //225
#define ENERGY_INTERVAL        4

#define LOOP_ERR_MAX           1000
//#define  CMOBINE_LOGIC_MAX     32//32//60

#define SMOKE_GATE_MIN         40
#define SMOKE_GATE_DEFAULT     120
#define SMOKE_GATE_MAX         200

#define TEMP_GATE_MIN          50
#define TEMP_GATE_DEFAULT      80
#define TEMP_GATE_MAX          100

#define ADD                  1
#define REDUCE               0

#define ALL_SENSOR                3
#define NORMAL_STATUS          0xaa


#define  TRAIT_ACTIVE       0
#define  TRAIT_ISOLATE      1
#define  TRAIT_UNCHECK      2
#define  TRAIT_BAK          3

//2017
#define  SET_VALUE_NULL  	       0
#define  SET_VALUE_ADDRESS	       1
#define  SET_VALUE_STANDARD        2
#define  SET_VALUE_AVE_INF         4
#define  SET_VALUE_TEMP_AVE        4
#define  SET_VALUE_AVE_BLUE        5
#define  SET_VALUE_GATE8           6
#define  SET_VALUE_TRAIT           7
#define  SET_VALUE_GATE16          8 //16bit
#define  SET_VALUE_GATE16L         4

//2017
#define RET_NULL             0
#define RET_VERSION          1
#define RET_DEVICE_TYPE      2
#define RET_VALUE1           3
#define RET_VALUE2           4
#define RET_AVE              5
#define RET_TEMP1            6
#define RET_TEMP2            7
#define RET_AVE_TEMP         8
#define RET_GATE             9
#define RET_TEMP_GATE        10
//#define RET_VALUE16        11   //16bit

#define RET_VALUE_1A          3   //16bit
#define RET_VALUE_1B          5   //16bit
#define RET_VALUE_1C          7   //16bit

#define RET_VALUE_2A          9   //16bit
#define RET_VALUE_2B          11   //16bit
#define RET_VALUE_2C          13   //16bit
#define RET_VALUE_POWER_CA    15   //16bit  20240428 增加电流
#define RET_VALUE_POWER_CB    17   //16bit  20240428 增加电流
#define RET_VALUE_POWER_CC    19   //16bit  20240428 增加电流


#define RET_GATEWAY_VALUE1    3
#define RET_GATEWAY_VALUE2    4
#define RET_GATEWAY_VALUE3    5
#define RET_GATEWAY_VALUE4    6
#define RET_GATEWAY_VALUE5    7   //
#define RET_GATEWAY_VALUE6    9   //



#define RET_POWER_BATTERY1              3
#define RET_POWER_BATTERY2              4
#define RET_POWER_BATTERY3              5
#define RET_POWER_BATTERY4              6

#define RET_POWER_DISCHARGE_CURRENT     7
#define RET_POWER_CHARGE_CURRENT        8

#define RET_POWER_DISCHARGE_VOLT        9   //
#define RET_POWER_CHARGE_VOLT           11   //

#define RET_EPS_PROG                    13



#define RET_CONTROLLER_ALARM1           4
#define RET_CONTROLLER_ALARM2           8
#define RET_CONTROLLER_ALARM3           12
#define RET_CONTROLLER_ALARM4           16








#define CMD_BUSM_NULL                 0
#define CMD_BUSM_PATROL               1
#define CMD_BUSM_RETURN_VALUE1        2  //同时兼火警确认，当读取此数据后，探测器会点亮灯
#define CMD_BUSM_RETURN_VALUE2        3
#define CMD_BUSM_RETURN_VALUE3        4
#define CMD_BUSM_RETURN_VALUE4        5
#define CMD_BUSM_RETURN_MEMORY        6
#define CMD_BUSM_SET_VALUE            7
#define CMD_BUSM_CONTROL              8
#define CMD_BUSM_SET_LED              9

#define CMD_BUSM_RETURN_VALUE_N       10 //单个复位   20180

#define CMD_BUSM_LINKAGE              11 //联动信息，可以按回路地址多线盘等联动。

#define CMD_BUSM_DISPLAY_SEND_ALARM   12
#define CMD_BUSM_DISPLAY_NOTE1        13
#define CMD_BUSM_DISPLAY_NOTE2        14
#define CMD_BUSM_DISPLAY_NOTE3        15
#define CMD_BUSM_DISPLAY_NOTE4        16
#define CMD_BUSM_SEND_TIME            17

#define CMD_BUSM_RETURN_ALARM         18  //每次返回4个字节
#define CMD_BUSM_RETURN_PROG          19  //每次返回4个字节  20220330

#define CMD_BUSM_SEND_ALARM           21    //20211025   发送8个字节

#define CMD_BUSM_SET_PROG             22  //20201031 add
#define CMD_BUSM_QUERY_HISTORY        23  //20210405 add




#define CMD_BUSM_LEARN                32
#define CMD_BUSM_MUTE                 33
#define CMD_BUSM_RESET                34
#define CMD_BUSM_CLEAR_ALARM          35
#define CMD_BUSM_QUERY_ALARM          36
#define CMD_BUSM_GET_ADDRESS          37
#define CMD_BUSM_INFORM_LOGIN         38
#define CMD_BUSM_QUERY_ID1            39
#define CMD_BUSM_QUERY_ID2            40
#define CMD_BUSM_SET_ADDRESS          41
#define CMD_BUSM_INTERVAL             42
#define CMD_BUSM_HYDRANT_LED          43  //20180601   用于点消火栓的LED

#define CMD_BUSM_ADJUST               44















#define END    1

#define CAP_RISE                2
#define CAP_FALL                1



//#define US_800                  800
#define US_300                    (300*25/32)  //极限为150us
#define US_500                    (500*25/32)  //极限为150us
#define US_600                    (600*25/32)
#define US_4000                   (4000*25/32)
#define US_176                    (176*25/32) //极限为176us


#define   MAX_BUS_REC               64   //在等待返回时，最大接收的数据数量，间隔20微秒
#define   MAX_NUM_LENGTH              6   //5->6//20210907
#define   MBUS_BEGIN_CCAPL            600//500
//#define   MBUS_BEGIN_CCAPL            600//500

#define   MBUS_DELAY_WIDTH           (50*25/32)//50// 45

#define   MBUS_BUS_MAX_BUFF           400
#define   MBUS_INTERVAL_WIDTH         (100*25/32)     //60        //60//50
#define   NET_INTERVAL_WIDTH          (45 *25/32)
#define   MBUS_SEND0_WIDTH            ((392*25/32 - MBUS_INTERVAL_WIDTH)*25/32)  //   400   limit 360
#define   MBUS_SEND1_WIDTH            ((656*25/32 - MBUS_INTERVAL_WIDTH)*25/32)  //  


#define   GBUS_SEND0_WIDTH            ((250*25/32 - MBUS_INTERVAL_WIDTH) )  //  20220222
#define   GBUS_SEND1_WIDTH            ((338*25/32 - MBUS_INTERVAL_WIDTH) )  //  
#define   GBUS_SEND2_WIDTH            ((458*25/32 - MBUS_INTERVAL_WIDTH) )  //  20220222
#define   GBUS_SEND3_WIDTH            ((620*25/32 - MBUS_INTERVAL_WIDTH) )// 

//#define   MBUS_INTERVAL_WIDTH         (65)     //60        //60//50
//#define   NET_INTERVAL_WIDTH          (45)
//#define   MBUS_SEND0_WIDTH            ((392 - MBUS_INTERVAL_WIDTH))  //   400   limit 360
//#define   MBUS_SEND1_WIDTH            ((656 - MBUS_INTERVAL_WIDTH))  //


//#define   GBUS_SEND0_WIDTH            ((250 - MBUS_INTERVAL_WIDTH) )  //  20220222
//#define   GBUS_SEND1_WIDTH            ((338 - MBUS_INTERVAL_WIDTH) )  //
//#define   GBUS_SEND2_WIDTH            ((458 - MBUS_INTERVAL_WIDTH) )  //  20220222
//#define   GBUS_SEND3_WIDTH            ((620 - MBUS_INTERVAL_WIDTH) )//


#define   NET_SEND0_WIDTH             (128 - MBUS_INTERVAL_WIDTH)  //  20211018
#define   NET_SEND1_WIDTH             (192 - MBUS_INTERVAL_WIDTH)  //  
#define   NET_SEND2_WIDTH             (256 - MBUS_INTERVAL_WIDTH)  //  20211018
#define   NET_SEND3_WIDTH             (320 - MBUS_INTERVAL_WIDTH)  // 

#define   HNET_SEND0_WIDTH            ( 90 - NET_INTERVAL_WIDTH)  //  20211018
#define   HNET_SEND1_WIDTH            (106 - NET_INTERVAL_WIDTH)  //  
#define   HNET_SEND2_WIDTH            (126 - NET_INTERVAL_WIDTH)  //  20211018
#define   HNET_SEND3_WIDTH            (150 - NET_INTERVAL_WIDTH)  // 


#define   HNET_BROADCAST0_WIDTH       90//128    //176 //  496 * 2      
#define   HNET_BROADCAST1_WIDTH       150//192    //256    //1096 * 2


#define   NET_BROADCAST0_WIDTH       128    //176 //  496 * 2      
#define   NET_BROADCAST1_WIDTH       192    //256    //1096 * 2

//#define   REC0_WIDTH              176      //496 * 2
//#define   REC1_WIDTH              368      //896 * 2

//#define   MBUS_BROADCAST0_WIDTH       (200)    //176 //  496 * 2
//#define   MBUS_BROADCAST1_WIDTH       (368)    // 1096 * 2
#define   MBUS_BROADCAST0_WIDTH       (200*25/32)    //176 //  496 * 2      
#define   MBUS_BROADCAST1_WIDTH       (368 *25/32)    // 1096 * 2

//#define   NET_BROADCAST0_WIDTH       128    //176 //  496 * 2
//#define   NET_BROADCAST1_WIDTH       256    // 1096 * 2
//光和电的宽度    150 和320

#define   MBUS_REC_MAX                500
#define   MBUS_REC_MIN                100
#define   MBUS_REC_MID                250

#define   MBUS_BROADCAST_MIN          80  //320*2    
#define   MBUS_BROADCAST_MAX          500  //1450*2
#define   MBUS_BROADCAST_MID          280  //822*2

#define  MBUS_RECEIVE_LENGTH             32
#define  MBUS_HIGH                        1
#define  MBUS_LOW                         0
#define  MBUS_TURN                        2
#define  MBUS_KEEP                        3
#define  ON                          1
#define  OFF                         0
#define  NO_OUT                      3
#define  OK                          1
#define  NOK                         0



// //以下探测器种类定义

//#define NULL_SENSOR       255
////ganyan
//#define SCI10         10
//#define SCI11         11
//#define SCI12         12
//#define SCI13         13
//#define SCI14         14
////ganwen
//#define SCI15         15
//#define SCI16         16
//#define SCI17         17
//#define SCI18         18
//#define SCI19         19
////shoubao
//#define SCI20         20
//#define SCI21         21
//#define SCI22         22
//#define SCI23         23
//#define SCI24         24
////xiaohuoshuan
//#define SCI25         25
//#define SCI26         26
//#define SCI27         27
//#define SCI28         28
//#define SCI29         29
////输入
//#define SCI30         30
//#define SCI31         31
//#define SCI32         32
//#define SCI33         33
//#define SCI34         34
////非编码
//#define SCI35         35
//#define SCI36         36
//#define SCI37         37
//#define SCI38         38
//#define SCI39         39
////输出
//#define SCI40         40
//#define SCI41         41
//#define SCI42         42
//#define SCI43         43
//#define SCI44         44
////输入输出
//#define SCI45         45
//#define SCI46         46
//#define SCI47         47
//#define SCI48         48
//#define SCI49         49
////声光
//#define SCI50         50
//#define SCI51         51
//#define SCI52         52
//#define SCI53         53
//#define SCI54         54
////显示盘
//#define SCI55         55
//#define SCI56         56
//#define SCI57         57
//#define SCI58         58
//#define SCI59         59



////防火门
//#define SC3310         100       //     门磁
//#define SC3320         101       //     防火门模块
//#define SC3330         102       //
//#define SC3340         103       //
//#define SC3350         104       //









#define MBUS_SEND_TYPE_CHECK         1
#define MBUS_SEND_TRAIT              2
#define MBUS_SEND_PATROL             3
#define MBUS_SEND_CONTROL            4
#define MBUS_SEND_ASK_VERSION        5
#define MBUS_SEND_GATE8              6
#define MBUS_SEND_GATE16             7
#define MBUS_SEND_GATE16L            8
#define MBUS_SEND_ASK_VALUE1         9
#define MBUS_SEND_ASK_VALUE2         10
#define MBUS_SEND_ASK_AVE            11

#define MBUS_SEND_SET_LED            12



#define MBUS_SEND_ALARM              13     //给显示盘发送报警信息
#define MBUS_SEND_NOTE1              14
#define MBUS_SEND_NOTE2              15
#define MBUS_SEND_NOTE3              16
#define MBUS_SEND_NOTE4              17
#define MBUS_SEND_TIME               18

#define MBUS_SEND_ASK_VALUE21         19
#define MBUS_SEND_ASK_VALUE22         20
#define MBUS_SEND_ASK_VALUE23         21
//#define MBUS_SEND_ALARM_VERIFY        22

#define MBUS_SEND_ALARM_NET           23

#define MBUS_RETURN_PROG      24
#define   NO_ANSWER_TIMES  40  //定义登录没有返回的次数，当超过这个次数后，表示没有新的部件




struct RrecordStru
{
    uint8 IdArray[6];
    uint8 Address;
    uint8 SubAddr;
};

//struct prog_record_stru
//{
//    uint8 SensorType;   //  见产品表
//    uint8 Trait;            //  7 inputmode1 6 iuputmode2 5 OutLinebreak  4 InLineBreak   3 2 outputmode1/2  1 bak  0  blink
//    //  inputmode  0表示1动作，1表示0动作
//    //  Linebreak   0表示不检测， 1表示检测
//    //  bak  备用
//    //  Blink:1    0表示不闪灯，1表示闪灯0表示不闪灯，1表示闪灯
//    //  76 表示烟温感工作模式
//    uint16 Block;           //  0-65536
//    uint8 Active;            // active:2  0表示在线，1表示隔离 2表示不检测是否在线 3 备用
//    uint8 Bak1;
//    union
//    {
//        struct
//        {
//            uint16 Gate1;
//            uint16 Gate2;
//            uint8 ActLog;
//            uint8 Delay;
//        } Detector;
//        struct
//        {
//            uint8 DeviceType;            //check device  type //control device type
//            uint8 ActLog;               //  765 ???? 43210  ????
//            uint8 Delay;                //second 0-255
//            uint8 DeviceType2;
//            uint16 TwinBlock;
////            uint8 ActLog2;
////			uint8 Delay2;
//        } Module;
//        struct
//        {
//            uint8 Area;  //????
//            uint8 Null;

//        } Display;
//        struct
//        {
//            uint8 Null[3];

//        } Gas;
//        struct
//        {
//            uint8 null;
//        } Diy;
//    } Device;
////    uint8 Annotate[20];
//};




struct prog_stru
{
    uint8 SensorType;   //  见产品表
    uint8 Trait;            //  7 inputmode1 6 iuputmode2 5 OutLinebreak  4 InLineBreak   3 2 outputmode1/2  1 bak  0  blink
    //  inputmode  0表示1动作，1表示0动作
    //  Linebreak   0表示不检测， 1表示检测
    //  bak  备用
    //  Blink:1    0表示不闪灯，1表示闪灯0表示不闪灯，1表示闪灯
    //  76 表示烟温感工作模式
    uint16 FireZone;        //防火分区
    uint16 Active: 4;       //active:2  0表示在线，1表示隔离 2表示不检测是否在线 3 备用
    uint16 Unit: 4;         //单元号 主要用于声光0表示不显示，7表示地下室，要显示层但不显示单元
    uint16 Floor: 8;        //层  偏移10层 -10~245层  用于阀的联动
    uint8  Building;        //楼号
    uint8  SmokeZone;       //防烟分区  防烟不能跨主机
    union
    {
        struct
        {
            uint16 Gate1;
            uint16 Gate2;
            uint8 ActLog;   //detector act
            uint8 Delay;    //delay detector
            uint8 Bak[2];
        } Detector;
        struct
        {
            uint16 TwinZone;             //并列防火分区
            uint16 SpyZone;             //独立分区
            uint8 DeviceType;           //check device  type //control device type   指示分机的位号
            uint8 ActLog;               //  765 ???? 43210  ????
            uint8 SpyActLog;            // 双逻辑
            uint8 Delay;                //second 0-255
        } Module;
        struct
        {
            uint8 Area;    //显示区域，按区按层等。
            uint8 Mode;    //显示方式，显示备注和不显示备注
            uint8 Null;    //

        } Display;
        struct
        {

            uint16 TwinZone;             //并列防火分区
            uint16 SpyZone;             //独立分区
            uint8 Auto;
            uint8 ActLog;               //  765 ???? 43210  ????
            uint8 SpyActLog;            // 双逻辑
            uint8 Delay;                //second 0-255
        } Gas;
        struct
        {
            uint8 ActLog;
            uint8 Num;
            uint8 Id[6];
        } Indicator;
        struct
        {
            uint8 Book[4];
            uint8 Type;
            uint8 Bak;
        } Controller;

        struct
        {
            uint8 null;

        } Diy;
    } Device;
//    uint8 Annotate[16];
};

union un_alarmb
{
    struct alarm_stru_b
    {
        uint8  AlarmType;     	//报警类型
        uint8  SensorType;    	//传感器类型
        uint8  Channel;	      	//回路
        uint8  Address;       	//地址
        uint16 FireZone;      	//防火分区
        uint8  Controller;    	//控制器
        uint8  DeviceType;    	//设备类型
        uint8  SonAddr;       	//子地址
        uint8  GrandsonAddr; 	//子地址
        uint8  SmokeZone;     	//防烟分区
        uint8  Building;      	//栋
        uint8  Unit;          	//单元
        uint8  Floor;         	//层

        uint16 Value;         	//检测值  //20211025 move

        uint32 Year: 6;
        uint32 Month: 4;
        uint32 Day: 5;
        uint32 Hour: 5;
        uint32 Minute: 6;
        uint32 Second: 6;
        uint8  Annotate[16];  	 //备注信息
    } Stru;
    uint8 SendBuff[36];
};


union pro_union
{
    struct prog_stru  Stru;
    uint8 Array[16];
};

//总共约9k，
struct BusStr
{

    uint32 ReceiveBuff[MBUS_RECEIVE_LENGTH + 1];   //总线数据接收缓冲区  0.12k
    uint32 SendBuff[MBUS_BUS_MAX_BUFF + 1];        //总线数据发送缓冲区  400*4=1.6k
    uint32 CommunionRecBuff[5];                //交互接收缓冲区
    uint16 RecArray[40 * 2]; //20190126  20231211 改
    uint16 RecArrayVoltage[40 * 2]; //20190126  20231211 改
    uint16 Gate;//20231211
    uint16 Gate16;    //gate16L和gate16共用，用于发送数据前保存
    uint8 RecArrayCnt;
    uint8 RecPlus;
    uint8 BroadcastCnt;              //
    uint8 ValidBuff[5];                     //发送的有效数据
    uint8 ValidVerify;
    uint8 SensorFrontID[4];                 //存放传感器号码
    uint8 SensorID[7];                      //存放传感器号码   6->7  20200907
    uint8 SendCount;                        //发送计数器
    uint16 BuffCnt;                         //缓冲区计数
    uint16 SendLength;                      //所要发送的数据长度
    uint8  ReceiveLength;                   //接收数据长度
    uint32 PulseWidth;                      //所测脉冲宽度
    uint16 ReceiveCount;                    //普通模式接收计数器
    uint8 BroadcastRecCnt;                  //交互方式接收计数
    uint8 Verify;                           //发送校验
    uint8 RecordCount;                      //记录计数
    uint8 RecordCountBak;
    uint8 BroadcastTotal;
    uint16 DataVerify;     //prgramdata verify
    uint32 	TcValue;
    uint8 Address;
    uint8 Channel;
    uint8 LedData;
    uint8 LedAddr;
    uint8 ActAddr;
    uint8 ActData;
    uint8 SpyData;
    uint8 SpyAddr;
    uint8 SpyBuff[20];
    uint8 Patrol;
    uint8 Login;
    uint8 Cmd;

    uint8 Busy;

    uint8 InitOver;

    uint8 DisplayAlarmAddr;    //正在发送报警信息的地址
    uint8 FireAddr;
    uint8 FaultAddr;

    uint8 DisplayAlarmType;
    uint8 DisplayDataReady;
    uint8 DisplayDataLookupOk;
    uint8 DisplaySendCount;

    uint8 RecPatrolOk;

    uint8 SendOk;
    uint8 ReceiveOk;
    uint8 IsShort;
    uint16 ShortCnt;
    uint8 OverLoad;
    uint16 IOverLoadCnt;
    uint16 OverLoadCnt;
    uint16 LoopErrCnt;
    uint16 Energy;
    uint16 PatrolEnergy;

    uint8  LoopShort;
    uint8  LoopFault;

    uint8 IntervalEnable;
    uint8 SoundOn;
    uint8 NeedBroadcast;
    uint8 BroadcastErr;
    uint8 NeedFastAlarm;

    uint8 FastBuff[20];
    uint8 FastCmd;
    uint8 NoteVerify;


    uint8 NumberMain;
    uint8 NumberBak;

    uint8 State;
    uint8 LoopCount;
    uint8 MainLoop;
    uint8 ActCount;
    uint8 CheckValueType;
    uint16 SecSysBegin;
    uint8 PatrolCount;

    uint16 Current[10];
    uint16 AveCurrent;

    uint16 CurrentBak;
    uint8 DisplayNum;
    uint8 ControllerNum;
    uint8 Null;
    uint8 DisplayArray[ADDR_MAX];

    uint8 Capacity;
    uint8 ControlModuleNum;
    uint8 ControlModuleArray[ADDR_MAX];

    uint8 ControlBuff[ADDR_MAX];
    uint8 ControlHead;
    uint8 ControlTail;

    uint8 BookNum;//202111201
    uint8 BookArray[ADDR_MAX + 2];
    uint8 BookCnt;
    uint8 PreChargeStart;
    uint8 PreChargePwm;
    uint8 PreChargeCount;
//短路检测相关
    uint8 ShortCheck;    //正在进行短路检测
    int  ShortConfirmCount;
    uint8 ReStart;
    uint8 ShortConfirm;
    uint8 ConfirmCurrentCount;



//   struct RrecordStru SensorRecord[2];      //用于登录部件，占用8*250=2k，可以放在系统缓冲区内

    uint8 DisplaySendBusy;

    union un_alarmb Display;
    OS_EVENT EventSendOk;
    OS_EVENT EventReceiveOk;
    OS_EVENT EventIdle;
    uint8    BeginAdCount;
    uint8    BeginReceive;
//		uint16   UpCurrent;    //高端出电流
//		uint16   DownCurrent;  //低端入电流

    union pro_union ProgData[ADDR_MAX];    //编程数据，16*250=4k

    uint8   Model3Count;    //模块的模式3计数，当达到次数后，关闭模块
    uint8 RecOver;  //接收结束，不代表收正确
    uint8 SendReady;
    uint8 BusPositiveLeak;
    uint8 BusNegativeLeak;
    uint32   ShortTimesPower;
    uint8   NoAnswerCount;//用于记录登录没有应答的次数，当大于一定数量后，就表示登录完成，没有新的部件了
    uint8   HaveReset;    //是否已经复位，开机默认要清除一次
    uint8   NeedCheckBrand;//需要检查品牌，在主板向回路板发送的SET——ID后启动
    uint8   LoginCount;    //登录的计数，开机后，每17次进行一次
    uint8   LoginCount2;   //如果登录完成一遍以后，每隔几分钟再登录一次，用于计数

    uint8   FaultAddrFast;  //加速巡检的故障地址

    uint16  BeginHighVol;    //初始的高电平
    uint8   BeginLowCnt;  //开始出现低电平的时刻
    uint16  BeginLowCurr;   //开始出现低电平的电压
    uint16  HighCurrent;    //电流的最高点电流
    uint16  LowVoltage;     //返回脉冲时最低点电压
    uint32   ShortTimes;   //20250109 短路的次数，第一次不报短路
    uint16   ModulePatrolCount;//定时启动已经启动过的模块
		uint8   bAutoBak;



};

union display_un
{
    struct
    {
        uint32 AlarmType: 2;
        uint32 SensorType: 3;
        uint32 Hour: 5;
        uint32 Minute: 6;
        uint32 Channel: 8;
        uint32 Address: 8;
    } Stru;
    uint8 Array[4];
};
union display_un_h
{
    struct
    {
        uint32 AlarmType: 3;
        uint32 SensorType: 5;
        uint32 Hour: 5;
        uint32 Minute: 6;
        uint32 Channel: 5;
        uint32 Address: 8;
    } Stru;
    uint8 Array[4];
};

union display_un_addr
{
    struct
    {
        uint32 Unit: 3;
        uint32 Channel: 5;
        uint32 Addr: 8;
        uint32 Building: 8;
        uint32 Floor: 8;
    } Stru;
    uint8 Array[4];
};
struct iso_time_stru
{
    uint8 Month;
    uint8 Day;
    uint8 Hour;
    uint8 Minute;
};

//需要优化，每个探测器占用字节较多，54字节
//预计可以减少一半,2024年6月18日，到达32字节
struct data_stru
{
    uint8 SensorType;                 //传感器类型  // 可优化，从prog获取
    uint8 Trait;                      //特性        // 可优化，从prog获取
//    uint16 FireZone;                    //4  区号   // 可优化，从prog获取
//    uint16 TwinZone;                    //放在模块的结构里            // 可优化，从prog获取
//    uint8 Unit;          //单元号 主要用于声光0表示不显示，7表示地下室，要显示层但不显示单元  // 可优化，从prog获取
//    uint8 Floor;         //层  偏移10层 -10~245层  用于阀的联动           // 可优化，从prog获取
//    uint8 Building;        //楼号                                         // 可优化，从prog获取
//    uint8 SmokeZone;       //防烟分区  防烟不能跨主机                     // 可优化，从prog获取

//  uint8 ControlByte;        //放在模块的结构里
//    uint8 SecondCount;

    uint8 ComFaultTime;
    uint8 ComFaultTimeFast;   //加速故障检测的计数器，不能太频繁检测部件

    uint8 Status;
//    uint16 PreSecondCount;            //放在探测器专用的计数器中

    uint8 Gate8;


//     uint16 bAlarm:1;
    uint16 bFire: 1;                   //火警状态
    uint16 bFault: 1;                  //智能部件故障//通讯错误
    uint16 bTypeError: 1;              //类型错误
    uint16 bActive: 1;                  //是否在线。
    uint16 bPreFire: 1;                  //预警
    uint16 Isolate: 2;                //是否屏蔽。// active:2  0表示在线，1表示隔离 2表示不检测是否在线 3 备用
    uint16 bProgram: 1;                //编程标志
    uint16 bDelay: 1;                //延时标志
		uint16 bFourSensor:1;
//     uint16 ValueChannel:3;




    //以下所有的智能模块共用发送的命令状态
    uint16 bSendPatrol: 1;       //巡检
    uint16 bSendTypeVerify: 1;  //发送类型检验
    uint16 bSendAskVersion: 1;   //查询版本。

    uint16 bSendTrait: 1; //Flash:1;
    uint16 bSendReset: 1;

    uint16 bSendControlByte: 1;
    uint16 bSendAskValueAve: 1;

    uint16 bSendGate8: 1;
    uint16 bSendGate16: 1;
    uint16 bSendGate16L: 1;

    uint16 bSendTime: 1;
    uint16 bBrandError: 1;


    union sensor_stru
    {
        struct
        {
            uint8 Average;              //平均值
            uint8 Value1;               //检测值1
            uint8 Value2;               //检测值2
            uint8 Cnt;                  //报警计数，计时？//20240125
            uint16 bSensorErr: 1;       //传感器故障   提上来了，要不温传感故障
            uint16 bGateErr: 1;         //门限错误
            uint16 bOld: 1;             //老化故障
            uint8 InLineFaultTime;         //放在模块的结构里
            uint8 InLine2FaultTime;      //放在模块的结构里
            uint8 UnprogramCount;             //未编计数器，既然没有编程，也没有其他功能，可以放在模块的任何一个计数器中

        } Smoke;
        struct temp_stru
        {
            uint8 Average;             //温度平均值
            uint8 ValueOut;            //外温
            uint8 ValueIn;             //内温
            uint16 bSensorErr: 1;      //传感器故障
//            uint16 bSendCalculateAve:1; //计算平均值
//            uint16 bSendGate:1;         //发送阀值
//            uint16 bSendAskAve:1;
//            uint16 bSendAskValueOut:1;       //发送检测1
//            uint16 bSendAskValueIn:1;       //发前检测2
//			uint16 bAskGate:1;   //
        } Temp;
        struct methane_stru
        {
//            uint8 Average;             //温度平均值
            uint16 Value1;             //
            uint16 Value2;             //
            uint16 bSensorErr: 1;      //传感器故障
            uint16 bGateErr: 1;
            uint16 bSendTime: 1;
            uint8 Delay;                //second 0-255
            uint8 InLineFaultTime;         //放在模块的结构里
            uint8 DelaySecond;                //放在部件专用计数器中
            uint16 Gate16;             //放在模块内部
        } Methane;

        struct module_stru
        {   //
            uint16 bInputLineFault: 1;            //断线
            uint16 bInputLineFault2: 1;           //断线
            uint16 bInputAct: 1;                  //
            uint16 bInputAct2: 1;                 //
            uint16 bOutLineFault: 1;
            uint16 bOutLineFault2: 1;
            uint16 bOutAct: 1;             //动作
            uint16 bOutAct2: 1;             //动作

            uint16 bOutFault: 1;   //

            uint16 bLogic: 1; //or and


            uint8 Value1;
            uint8 Value2;
//			uint8 DeviceType;           //control device type
//			uint8 ActLog;               // 0-10
//			uint8 Delay;                //second 0-255
//			uint8 DeviceType2;
//			uint8 ActLog2;
//			uint8 Delay2;


//			uint16 TwinZone;            //并列防火分区      20210907
//            uint16 SpyZone;             //独立分区
            uint8 DeviceType;           //check device  type //control device type   指示分机的位号
            uint8 ActLog;               //  765 ???? 43210  ????
            uint8 SpyActLog;            // 双逻辑
            uint8 Delay;                //second 0-255
            uint8 ControlByte;        //放在模块的结构里
            uint8 InLineFaultTime;         //放在模块的结构里
            uint8 OutLineFaultTime;      //输出线检测
            uint8 InLine2FaultTime;      //放在模块的结构里
            uint8 OutLine2FaultTime;          //放在模块的结构里
            uint8 DoorFaultTime;              //放在防火门的计数器中
            uint8 DelaySecond;                //放在部件专用计数器中
//           uint16 TwinZone;                    //放在模块的结构里            // 可优化，从prog获取

        } Module;
        struct display_stru
        {
            uint16 FireHead;
            uint16 FaultHead;
            uint8 Area;
            uint8 Mode;
//            uint16 bSendNote1:1;          //
//            uint16 bSendNote2:1;          //
//            uint16 bSendNote3:1;          //
//            uint16 bSendNote4:1;          //
//            uint16 bSendTime:1;           //
            uint16 bSendAlarm: 1;
            uint8 FaultCount;                 //专用于显示盘，可以放在显示盘的计数器中
        } Display;

        struct power_stru
        {
            uint16 Value[9];            //2024年5月修改，增加到9    此处占用了太大的空间
            uint16 bTotalOverloadErr: 1;      //传感器故障
            uint16 bSensorErr2: 1;      //传感器故障
            uint16 bSensorErr3: 1;      //传感器故障

            uint16 bLowVoltage: 1;
            uint16 bHighVoltage: 1;
            uint16 bLowVoltage2: 1;
            uint16 bHighVoltage2: 1;
            uint16 bErrVoltage: 1;
            uint16 bErrVoltage2: 1;
            uint16 bLackVoltage: 1;
            uint16 bLackVoltage2: 1;
            uint16 bOverLoadingA: 1;
            uint16 bOverLoadingB: 1;
            uint16 bOverLoadingC: 1;
            uint16 bNoVoltage: 1;
            uint16 bNoVoltage2: 1;
            uint16 Gate16;             //放在模块内部
            uint16 Gate16L;            //放在模块内部

        } Power;
        struct leak_stru
        {
            uint16 Value[4];
            uint16 bLeak1: 1;
            uint16 bLeak2: 1;
            uint16 bLeak3: 1;
            uint16 bLeak4: 1;
            uint16 bSensorErr1: 1;      //传感器故障
            uint16 bSensorErr2: 1;      //传感器故障
            uint16 bSensorErr3: 1;      //传感器故障
            uint16 bSensorErr4: 1;      //传感器故障
            uint16 bTemp1: 1;           //temp
            uint16 bTemp2: 1;
//            uint16 bSendTempGate:1;
//            uint16 bSendLeakGate:1;
            uint16 Gate16;             //放在模块内部
        } Leak;
        struct gate_stru
        {
            uint8 Value[4];
            uint16 bAcFault: 1;
            uint16 bBatteryFault: 1;
            uint16 bPhoneFault: 1;
            uint16 bBusShort: 1;
            uint16 bSensorErr1: 1;      //传感器故障
            uint16 bSensorErr2: 1;      //传感器故障
            uint16 bSensorErr3: 1;      //传感器故障
            uint16 bSensorErr4: 1;      //传感器故障
            uint16 bTemp1: 1;           //temp
        } Gateway;
        struct controller_stru
        {
            uint16 SendHead;
            uint16 SendTail;
            uint8 Book[4];
            uint8 Type;
        } Controller;


    } Sensor;
};







#define BLOCK_SAME              0
#define BLOCK_CORRELATE         1
#define HALF_BLOCK_SAME         2
#define HALF_BLOCK_CORRELATE    3
#define FRONT_BLOCK_SAME        4
#define HIGH_BLOCK_SAME         5
#define BLOCK_COMBINE           6
#define BLOCK_OR                7




#define FIREZONE_SAME       0
#define FIREZONE_CORRELATE  1
#define FIREZONE_HALF       2
#define FIREZONE_ANY        3
#define SMOKEZONE_SAME      4
#define FLOOR_CORRELATE     5
#define UNIT_SAME           6
#define BUIILDING_SAME      7









//#define LINK_NO                      0
//#define LINK_TWO_FIRE                1
//#define LINK_ANY_FIRE                2
//#define LINK_ANY_HAND                3
//#define LINK_TWO_FIRE_OR_HAND        4
//#define LINK_ANY_HYDRANT             5
//#define LINK_FIRE_OR_SUPERVISE       6
//#define LINK_SMOKE_AND_TEMP          7
//#define LINK_PRESS_KEY               8
//#define LINK_CURRENT                 9
//#define LINK_PRESSKEY_AND_CURRENT    10
//#define LINK_ANY_ACT                 11
//#define LINK_ANY_FEEDBACK            12
//#define LINK_ANY_SUPERVISE           13
//#define LINK_FIRE_SUPERVISE_HYDRANT  14

//#define LINK_TWO_SENSOR_FIRE         15
//#define LINK_SMOKE_VALVE             16
//#define LINK_WIND_VALVE              17
//#define LINK_FIRE_AND_HYDRANT        18

//#define LINK_TWO_FIRE_AND_SUPERVISE  19//20190326
//#define LINK_TWO_FIRE_AND_HYDRANT    20//20190326  20201218 or to and
//#define LINK_ANY_FIRE_AND_PRESS      21//20190326   20201218  two to one fire
//#define LINK_TEMP_VALVE              22
//#define LINK_TEMP_VALVE_OUT          23
//#define LINK_TWO_FIRE_ANTI           24  //20191028
//#define LINK_ANY_FIRE_ANTI           25  //20191112 一点反逻辑
//#define LINK_ANY_TWO_FIRE            26  //20191112   任意两火警，大区中
//#define LINK_SMOKE_AND_TEMP_OR_GAS   27  //
//#define LINK_TWO_FIRE_OR_WATER       28  //20201125  消火栓和水流都叫火警

//#define LINK_TWO_FIRE_HALF           29  //20201125  半区内同区两火警

//#define LINK_TWO_FIRE_HALF_BLOCK    30
//#define LINK_TWO_SMOKE_FIRE         31


#define LOGIC_AND   0
#define LOGIC_OR    1
#define BUS_CMD_ANSWER          250




#define ALARM_LINK_NO                      0
#define ALARM_LINK_ANY_FIRE                1
#define ALARM_LINK_ANY_ACT                 2
#define ALARM_LINK_ANY_FEEDBACK            3
#define ALARM_LINK_ANY_SUPERVISE           4

#define ALARM_LINK_TWO_FIRE                5
#define ALARM_LINK_TWO_SENSOR              6
#define ALARM_LINK_SMOKE_TEMP              7
#define ALARM_LINK_TWO_SUPERVISE           8

#define TYPE_LINK_ANY_SMOKE                9
#define TYPE_LINK_ANY_TEMP                 10
#define TYPE_LINK_ANY_HAND                 11
#define TYPE_LINK_ANY_HYDRANT              12
#define TYPE_LINK_ANY_CURRENT              13  // 水流指示   
#define TYPE_LINK_ANY_PRESS                14  // 压力开关
#define LINK_LINK_ANY_SMOKE_VALVE          15
#define LINK_LINK_ANY_WIND_VALVE           16
#define LINK_LINK_ANY_GAS                  17  //气体启停
#define LINK_LINK_TEMP_VALVE               18   //防火阀

//#define LINK_LINK_TEMP_VALVE               18   //防火阀



#define LINK_LINK_TWO_FIRE_AND_HYDRANT         19   //两火和一消  20220828
#define LINK_LINK_TWO_FIRE_OR_WIND_VALVE      20   //两火或一正压风阀
#define LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND     21   //两火除了两手报
#define LINK_LINK_FIRE_AND_HYDRANT         22   //两火除了两手报

#define LINK_LINK_TWO_HYDRANT         23   //两消  20240828
#define LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE         24   //两火或排烟阀  20240828




//#define DIY_LINK1                           26
//#define DIY_LINK2                           27
//#define DIY_LINK3                           28
//#define DIY_LINK4                           29
//#define DIY_LINK5                           30
//#define DIY_LINK6                           31






#define TRAIT_INPUT_MODE      7
#define TRAIT_INPUT_MODE2     6
#define TRAIT_OUTLINE_CHECK   5
#define TRAIT_INLINE_CHECK    4
#define TRAIT_OUTPUT_MODE     3
#define TRAIT_OUTPUT_MODE2    2
#define TRAIT_LOGIC           1   //0为或，1为与
#define TRAIT_BLINK           0

struct Com_stru
{
    uint8 Cmd;
    uint8 AlarmType;
    uint8 SensorType;
    uint8 Address;
    uint16 Block;
    uint8 Hour;
    uint8 Minute;

};

void MBusInit(uint8 channel);
extern struct sys_stru System;
//extern char LcdRowBuff[50];
//extern  struct record_stru const Record __attribute__((at(0x1000)));

extern void CopyString(uint8 *s, uint8 *ss, uint16 len);
extern void RefreshAlarmInfo(uint8 address, uint8 alarmType, uint8 add);

extern void NeatenAlarmInfo(uint8 channel, uint8 address, uint8 sonAddr, uint8 grandsonAddr, uint8 alarmType, uint8 SensorType, uint8 add);

void MBusDealwithModuleDelay(uint8 channel);
uint8 IsSameHalfFireZoneORTwinZone(uint16 j, uint16 fireZone, uint16 twinZone );
void FindSameZoneAND(uint16 j, uint8 alarmType, uint16 deviceType, uint16 *AlarmTotal, uint16 *DeviceTotal);
void FindSameZoneOR(uint16 j, uint8 alarmType, uint16 deviceType, uint16 *AlarmTotal, uint16 *DeviceTotal);
void PreCharge(uint8 channel, int delay_ms);
//void LinkageAutoAct(union un_alarm alarm,uint8 channel,uint8 add);
uint8 GetBuilding(uint8 channel, uint8 address);
uint16 GetFireZone(uint8 channel, uint8 address);
uint8 GetUnit(uint8 channel, uint8 address);
uint8 GetFloor(uint8 channel, uint8 address);
uint8 GetSmokeZone(uint8 channel, uint8 address);
uint16 GetTwinZone(uint8 channel, uint8 address);
uint16 GetSpyZone(uint8 channel, uint8 address);
extern struct RrecordStru SensorRecord[ADDR_MAX];      //用于登录部件，占用8*250=2k，可以放在系统缓冲区内

#define CHANNEL1   0
#define CHANNEL2   1
#define CHANNEL3   2
#define CHANNEL4   3
#define CHANNEL5   4
#define CHANNEL6   5
#define CHANNEL7   6
#define CHANNEL8   7


#define  OVERLOAD_GATE  1000



void CompareOutCallBackChannel_1(void);
void CompareOutCallBackChannel_2(void);
void CompareOutCallBackChannel_3(void);
void CompareOutCallBackChannel_4(void);
void CompareOutCallBackChannel_5(void);
void CompareOutCallBackChannel_6(void);
void CompareOutCallBackChannel_7(void);
void CompareOutCallBackChannel_8(void);

struct  LineStatusStru  {
    uint16_t  m_BeginLowCurrent[LOOP_MAX];  //当没有输出电流时，采集的低端的原始值

    uint16_t  m_HighCurrent[LOOP_MAX];  //实时采集的数据，包括发数低电平时
    uint16_t  m_LowCurrent[LOOP_MAX];
    uint16_t  m_OutVoltage[LOOP_MAX];

    uint32_t  m_RealHighCurrent[LOOP_MAX];   //在高电平时采集的数据
    uint32_t  m_EndHighCurrent[LOOP_MAX];  //高电平时的电流，需要在发送中断中保存，先不进行电流转换，原始数据，速度快些
    uint16_t  m_RealHighCurrentBuff[LOOP_MAX][MAX_LINE];
    uint16_t  m_AveHighCurrent[LOOP_MAX];

    uint32_t  m_RealLowCurrent[LOOP_MAX];
    uint32_t  m_EndLowCurrent[LOOP_MAX];   //转换为mA的数据

    uint16_t  m_RealLowCurrentBuff[LOOP_MAX][MAX_LINE];
    uint16_t  m_AveLowCurrent[LOOP_MAX];



    uint16_t  m_RealOutVoltage[LOOP_MAX];  //高电平时AD数据
    uint32_t  m_EndOutVoltage[LOOP_MAX];  //最终的高电平电压
    uint32_t  m_AveOutVoltage[LOOP_MAX];  //最终的高电平电压
    uint32_t  m_OutVoltageSum[LOOP_MAX];  //电压的总和
    uint16_t  m_OutVoltageCount[LOOP_MAX];//数量



    uint32_t  m_AdjustHighCurrent[LOOP_MAX];   //校准增加的电流
    uint16_t  m_AdjustHighCurrentBuff[LOOP_MAX][MAX_LINE];
    double    m_AveAdjustHighCurrent[LOOP_MAX];
    uint32_t  m_AdjustHighSum[LOOP_MAX];  //计算和
    uint16_t  m_AdjustHighCount[LOOP_MAX];


    uint32_t  m_AdjustLowCurrent[LOOP_MAX];  //校准时增加的电流
    uint16_t  m_AdjustLowCurrentBuff[LOOP_MAX][MAX_LINE];
    double    m_AveAdjustLowCurrent[LOOP_MAX];
    uint32_t  m_AdjustLowSum[LOOP_MAX];  //计算和
    uint16_t  m_AdjustLowCount[LOOP_MAX];

    uint16_t  CheckLineCount[LOOP_MAX];
    uint32_t  HighCount[LOOP_MAX]  ;   //变为高电平时开始清零，必须为1以上，才能够采集，再100微秒中断内增加
    uint16_t  ShortRealHighCurrent[LOOP_MAX]  ;   //变为高电平时开始清零，必须为1以上，才能够采集，在100微秒中断内增加

    uint16_t  m_ShortOldCurrent[LOOP_MAX];
    uint32_t  m_ShortCurrentSum[LOOP_MAX];  //短路时的电流和，用于计算短时间内的电流平均值
    uint16_t  m_ShortCurrentCount[LOOP_MAX];   //短路时的电流计数，计算平均值

    uint16_t  m_ShortOldVoltage[LOOP_MAX];
    uint32_t  m_ShortVoltageSum[LOOP_MAX];  //短路时的电压和，用于计算短时间内的电压平均值
    uint16_t  m_ShortVoltageCount[LOOP_MAX];   //短路时的电压计数，计算平均值



};

extern struct  LineStatusStru   LineStatus;

extern uint16_t  m_ReturnValue[MAX_RE_AD][LOOP_MAX];
extern uint16_t  m_OutVoltage[MAX_RE_AD][LOOP_MAX];


extern uint16_t  m_CurrentValue[MAX_RE_AD][LOOP_MAX];
extern uint16 GetVoltage(uint8 channel);
extern uint16 GetAveVoltage(uint8 channel);
extern uint16 GetHighCurrent(uint8 channel);



void CloseTimer(uint8 channel);
void CheckShortInt(void);
uint8 MBusControlType3(uint8 channel, uint8  dat);
void		SampleLowBeginCurrent(void);
uint8 MBusControlAllModuleActed(uint8 channel);
uint8 MBusControlSoundLight(uint8 channel, uint8  dat);

void InitFourSensor(void);
void DealFourSensor(void);
void  CheckMultAlarm(uint8 channel);

#define   LEAK_GATE    20    //总线泄露电流门限

#define  GetCurrent(channel) LineStatus.ShortRealHighCurrent[(channel)]*321/548
#define  GetVoltage(channel) LineStatus.m_RealOutVoltage[(channel)] * 3300 * 23 / 4096
#define  GetAveVoltage(channel) LineStatus.m_AveOutVoltage[(channel)] * 3300 * 23 / 4096



#define BOARD_2024     0    //老版本的接线板


#endif


