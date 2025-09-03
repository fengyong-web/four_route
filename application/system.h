

typedef unsigned          char uint8;
typedef unsigned short    int  uint16;
typedef unsigned          int  uint32;
typedef unsigned       __int64 uint64;

#include "RTOS.h"



#define  MULT_SENSOR_SUM   4   //多探测器模式的数量
#define  MULT_SENSOR_GATE  8   //多探测器模式下的报警阈值


#define BRAND                           BRAND_GD //  BRAND_SC//  //change brand 

#define BRAND_SC                        0
#define BRAND_GD                        1
#define BRAND_MPN                       2
#define BRAND_NST                       3
#define BRAND_LOS                       4


#define BUS_REC_MAX                     10
#define ALARM_BUFF_MAX                 320// 原来是1024，如果通信速度足够快，可以大幅度减少


#define CMD_BUS_PATROL                  1
#define CMD_BUS_ASK_VERSION             2
#define CMD_BUS_ASK_VERIFY              3
#define CMD_BUS_RESET                   4
#define CMD_BUS_ASK_ID                  5
#define CMD_BUS_ASK_STATUS              6
#define CMD_BUS_ASK_VALUE               7
#define CMD_BUS_LOGIN                   8
#define CMD_BUS_LOGIN_ESC               9
#define CMD_BUS_SET_ADDR                10
#define CMD_BUS_LEARN                   12
#define CMD_BUS_SET_LED                 13
#define CMD_BUS_MUTE                    14
#define CMD_BUS_SET_TIME                15
#define CMD_BUS_RETURN_ID               16
#define CMD_BUS_ISOLATE                 17
#define CMD_BUS_CONFIG                  18
#define CMD_BUS_ASK_TYPE                19
#define CMD_BUS_SET_ID                  20



#define CMD_BUS_SET_PROG                22    //20201031 add

#define CMD_BUS_QUERY_HISTORY           23   //20210405

#define CMD_BUS_RETURN_PROG             24    //20220330 add

#define CMD_BUS_BROADCAST_ALARM         25
#define CMD_BUS_ACT_ADDR                40
#define CMD_BUS_ACT_BLOCK               41  //按防火分区启停、按楼栋启停、按单元启停、按楼层启停、按防烟分区启停
#define CMD_BUS_ACT_TYPE                42
#define CMD_BUS_DATA_IN                 43

#define CMD_BUS_INTERVAL                44
#define CMD_BUS_DIY_DATA_IN             45
#define CMD_BUS_ADJUST                  46
#define CMD_BUS_HARD_RESET              47

#define CMD_BUS_ASK_DATA                48//
#define CMD_ASK_TIME                    49
#define CMD_ASK_LIST                    50   //20200331 发送LIST
#define CMD_BUS_ENERGENCY               51    //20200714 应急灯应急状态    
#define CMD_BUS_LINKAGE                 52   ///20201217 linkage bus 
#define CMD_BUS_ACT_GAS                 53    //20201126 add gas

#define CMD_BUS_AUTO_REG                55


#define CMD_BUS_ENTER_BOOTLOADER        62


#define CMD_BUS_BROADCAST_SOUND_LIGHT        67    //同时启停声光，加一个参数，0表示停止，1表示启动


#define  CMD_BUS_GET_CURRENT         68    //add,20250215@Juice; 
#define  CMD_BUS_SYNC_TIME_BASE      69    //




#define CMD_BUS_SEND_ALARM              100
#define CMD_BUS_STATUS                  101
#define CMD_BUS_ASK_ALARM               102
#define CMD_BUS_ASK_CONFIG              103


#define CMD_BUS_ANSWER                  250


//#define SENSOR_NO           0
//#define SENSOR_SCI10       1
//#define SENSOR_SCI11       2
//#define SENSOR_SCI30       3
//#define SENSOR_SCI20       4
//#define SENSOR_SCI22       5
//#define SENSOR_SCI81       6
//#define SENSOR_SCI32       7

#define GAS_CONTROLLER                0x01
#define ALARM_CONTROLLER              0x10

//#define DIRECT_CHANNEL        200
//#define GAS_CHANNEL           201









#define AUTO     0x0
#define MANUAL   0x1





#define   NORSYS    1
#define   OLD_KEY   0
#define   LARGE_ADDRESS  1
#define   ZN_WIDTH_ADJUST       55
#define   COLLECT    0
#define   MAX_ALARM    211
#define   MAX_SILENCE  5
#define   MAX_QITI     4
#define   MAXMENU     68
#define   BANK_LOOKUP_TOTAL  0
#define   BANK_CHECK_PUB  0
#define   BANK_GDZN_MODULE	1
#define   BANK_COMM  1
#define   BANK_ARC	1
#define   BANK_SIO  1
#define   BANK_LIANDONG  1
#define   MAX_DELAY_SEC 30
#define   MAX_TYPE    53 + 0xa1
#define   MAX_MENU_TAB   8

#define NORMAL_DIS   1
#define MENU_NORMAL  2
#define MENU_PROGRAM 3
#define YAN_SENSOR 4
#define WEN_SENSOR   2


#define CONSUMER     1
#define INSTALL      2
#define COMPANY      3


//fire
#define   ALARM_NO                  0     // 未知类型报警   
#define   ALARM_FIRE                1     // 火警
#define   ALARM_SUPERVISE           2     // 监管
#define   ALARM_PRE_FIRE            3     // 预警  
#define   ALARM_ACT                 4     // 启动
#define   ALARM_FEEDBACK            5     // 反馈  
#define   ALARM_STOP                6     // 停止 
#define   ALARM_FAULT               7     // 故障 
#define   ALARM_COM_FAULT           8     // 通讯故障                
#define   ALARM_OLD                 9     // 老化             
#define   ALARM_SENSOR_ERR         10     // 传感故障          
#define   ALARM_TYPE_ERR           11     // 类型错         
#define   ALARM_UNPROG             12     // 未编
#define   ALARM_ISOLATE            13     // 屏蔽
#define   ALARM_SHORT              14     // 短路
#define   ALARM_BREAK              15     // 断路
#define   ALARM_DELAY              16     // 延时
#define   ALARM_INPUT_LINE_FAULT   17     //输入线故障
#define   ALARM_OUTPUT_LINE_FAULT  18     //输出线故障
#define   ALARM_24V_FAULT          19     //24V电源故障
#define   ALARM_AC_FAULT           20     //20160405
#define   ALARM_BATTERY_FAULT      21     //ac
#define   ALARM_BUS_FAULT          22     //
#define   ALARM_OPEN               23
#define   ALARM_CLOSE              24
//#define   ALARM_OPEN2              25
//#define   ALARM_CLOSE2             26
#define   ALARM_CLOSE_FAULT        27
//act     0x20
#define   ALARM_POWER_ON           28     // 开机
#define   ALARM_POWER_OFF          29     // 关机
#define   ALARM_RESET              30     // 复位
#define   ALARM_CHECK              31     // 自检
#define   ALARM_OPEN_FAULT         32



#define  ALARM_LOW_VOLTAGE         33
#define  ALARM_HIGH_VOLTAGE        34
#define  ALARM_ERR_VOLTAGE         35
#define  ALARM_LACK_VOLTAGE        36
#define  ALARM_OVER_LOADING        37
#define  ALARM_NO_VOLTAGE          38

#define  ALARM_CREEPAGE            39
#define  ALARM_TEMP                40
#define  ALARM_AIR_PRESSURE        41     //20190930 ?
#define  ALARM_HYDRAULIC_PRESSURE  42

#define   ALARM_AUTO_ON             43   //20200612 add
#define   ALARM_AUTO_OFF            44
#define   ALARM_LIGHT_ERR           45
#define   ALARM_EMERGENCY           46
#define   ALARM_CHARGE              47

#define ALARM_TEL_LINE_FAULT        48//20230201
#define ALARM_BRAND                 49
#define ALARM_BUS_POSITIVE_LEAK     50
#define ALARM_BUS_NEGATIVE_LEAK     51


//#define  SENSOR_NO          0
//#define  SENSOR_SCI10       1
//#define  SENSOR_SCI11       2
//#define  SENSOR_SCI30       3
//#define  SENSOR_SCI20       4
//#define  SENSOR_SCI22       5
//#define  SENSOR_SCI81       6
//#define  SENSOR_SCI32       7


#define  DEVICE_INPUT        0
#define  DEVICE_PRESS        1
#define  DEVICE_CURRENT      2
#define  DEVICE_SINGEL       3

//	"消防设备",	 //0
//	"消防泵  ",
//	"喷淋泵  ",
//	"排烟风阀",
//    "正压风阀",
//    "排烟风机",   //5
//    "正压风机",
//    "挡烟垂壁",
//	"卷帘半降",
//	"卷帘全降",
//	"电梯迫降",//10
//	"消防电源",
//	"照明电源",
//	"消防警铃",
//	"消防广播",
//	"应急照明",//15
//    "防火门窗",
//	"通风空调",
//    "防火阀出",
//	"疏散指示",
//	"防盗输出", //20
//    "消防水幕",

#define DEVICE_FIRE         0
#define DEVICE_WIND_VALVE   4
#define DEVICE_SMOKE_VALVE  3
#define DEVICE_TEMP_VALVE   5//20190527
#define DEVICE_SPEAKER      14//20190527
#define DEVICE_ALARM        13//20190527
#define DEVICE_SOUND_LIGHT  23//20231122


#define DEVICE_WATER_PRESSURE        11  //20230321
#define DEVICE_WATER_LEVEL           12

/*
struct st_desc_txt_tbl const SensorTypePt[] = {
    { 0, "未知",        "Unknown ",             ""},
    { 1, "感烟",        "Smoke detector ",      ""},
    { 2, "感温",        "Heat detector ",       ""},
    { 3, "手报",        "Manual call point ",   ""},
    { 4, "消火栓",      "Hydrant point ",       ""},
    { 5, "输入",        "Input module ",        ""},
    { 6, "中继",        "Interface ",           ""},
    { 7, "输出",        "Output module ",       ""},
    { 8, "输入输出",    "I/O module ",          ""},
    { 9, "声光",        "VADs ",                ""},
    {10, "显示盘",      "Floor Repeater ",      ""},
    {11, "烟温复合",    "Multi-sensor detector ", ""},
    {12, "双输入",      "2-Input module ",      ""},
    {13, "双入双出",    "2-I/O module ",        ""},
    {14, "编码中继",    "Encode interface ",    ""},
    {15, "无线中继",    "Wireless interface",   ""},
    {16, "可燃气体",    "Methane sensor ",      ""},

    {17, "网卡",        "Network card ",        ""},
    {18, "气体喷洒",    "Gas module ",          ""},
    {19, "多线模块",    "Direct module ",       ""},
    {20, "控制器",      "Controller ",          ""},
    {21, "回路板",      "Loop card ",           ""},
    {22, "气体盘",      "Gas pan ",             ""},
    {23, "总线盘",      "Bus pan ",             ""},
    {24, "多线盘",      "Direct pan ",          ""},
    {25, "单常闭门",    "Single NC module ",    ""},
    {26, "双常闭门",    "Double NC module ",    ""},
    {27, "单常开门",    "Single NO module ",    ""},
    {28, "双常开门",    "Double NO module ",    ""},

    {29, "剩余电流",    "Creepage sensor ",     ""},
    {30, " 4路组合",    "4-C/H sensor ",        ""},
    {31, " 2路组合",    "2-C/H sensor ",        ""},
#if (0)
    {32, "三相压流",    "3-V/A sensor ",        ""},
#endif
    {32, "压流传感",    "3-V/A sensor ",        ""},
    {33, "三相电压",    "3-Voltage Sensor ",    ""},
    {34, "三相一压",    "Voltage Sensor ",      ""},
    {35, "单相压流",    "V/A Sensor ",          ""},
    {36, "单相电压",    "3Voltage Sensor ",     ""},
    {37, "单相一压",    "Voltage Sensor ",      ""},
    {38, "三相电流",    "3AC Sensor ",          ""},
    {39, "直流电流",    "DC Current ",          ""},
    {40, "继电器卡",    "Relay card ",          ""},
    {41, "存储卡",      "Storage card ",        ""},
    {42, "闭门器",      "Door shut ",           ""},
    {43, "自动开关",    "Auto switch ",         ""},
    {44, "放气门灯",    "Gas lamp ",            ""},
    {45, "启停按钮",    "Satrt&Stop button ",   ""},
    {46, "驱动器",      "Bus driver ",          ""},
    {47, "驱动电源",    "Drive power ",         ""},
    {48, "电话",        "Telephone ",           ""},
    {49, "喇叭",        "Speak ",               ""},
    {50, "余压",        "Pressure ",            ""},
    {51, "一氧化碳",    "CO Sensor ",           ""},
    {52, "余压控制器",  "Pressure Controller ", ""},

    {53, "指示灯",      "Indicator ",           ""},
    {54, "双指示灯",    "Dobule indicator ",    ""},
    {55, "照明灯",      "Flood light ",         ""},
    {56, "应急电源",    "EPS ",                 ""},
    {57, "地埋灯",      "Buried light",         ""},
    {58, "双地埋灯",    "Dobule buried light ", ""},
    {59, "楼层指示灯",  "Floor indicator ",     ""},
    {60, "灯具驱动模块","Light driver Module",  ""},
    {61, "水位显示盘",  "Water level display ", ""},
    {62, "一氧化碳控制器","CO Controll ",       ""},
    {63, "系统测试卡",  "System Test Card ",    ""},
    {64, "手动指示牌",  " ",    ""},

};
*/

#define  TYPE_NO            0
#define  TYPE_SMOKE         1
#define  TYPE_TEMP          2
#define  TYPE_HAND          3
#define  TYPE_HYDRANT       4
#define  TYPE_INPUT         5
#define  TYPE_INTERFACE     6
#define  TYPE_OUTPUT        7
#define  TYPE_INOUTPUT      8
#define  TYPE_SOUND_LIGHT   9
#define  TYPE_DISPLAY       10

#define  TYPE_SMOKE_TEMP    11
#define  TYPE_INPUT2        12
#define  TYPE_INOUTPUT2     13
#define  TYPE_BUS_GATEWAY   14   //家报

#define  TYPE_METHANE       16


#define  TYPE_NET                 17
#define  TYPE_GAS_MODULE          18
#define  TYPE_DIRECT_MODULE       19
#define  TYPE_CONTROLLER          20   //
#define  TYPE_BUS                 21    //回路板
#define  TYPE_GAS_PAN             22    //气体盘
#define  TYPE_BUS_PAN             23    //总线盘
#define  TYPE_DIRECT_PAN          24    //多线盘

#define  TYPE_CLOSE               25     //门磁
#define  TYPE_BI_CLOSE            26     //闭门器
#define  TYPE_OPEN                27     //防火门模块
#define  TYPE_BI_OPEN             28     //双门磁模块

#define  TYPE_CREEPAGE            29  //剩余电流漏电
#define  TYPE_CREEPAGE_4          30  //剩余电流4路
#define  TYPE_COMPLEX             31  //电气火灾复合式
//#define  TYPE_CREEPAGE_8        32


#define  TYPE_TRI_VA              32//    3530        34
#define  TYPE_TRI_VOLTAGE         33//   3532        35
#define  TYPE_TRI_V               34 //3531        36
#define  TYPE_ONE_VA              35//        3510        33
#define  TYPE_ONE_VOLTAGE         36 //3512        37
#define  TYPE_ONE_V               37 //3511        38
#define  TYPE_TRI_CURRENT         38 //  3520        39

#define  TYPE_RELAY               40
#define  TYPE_STORAGE             41
#define  TYPE_SHUT                42    //M64

#define  TYPE_AUTO                43
#define  TYPE_LAMP                44
#define  TYPE_ACT_STOP            45
#define  TYPE_BUS_DIRVE           46   //20181211
#define  TYPE_BUS_POWER           47

#define  TYPE_TELE                48   //20190824
#define  TYPE_SPEAKER             49
#define  TYPE_PRESSURE            50
#define  TYPE_CO                  51
#define  TYPE_PRESS_GATEWAY       52



#define  TYPE_INDICATOR_LIGHT     53    //指示灯
#define  TYPE_INDICATOR_LIGHT_D   54    //双指示灯
#define  TYPE_FLOODLIGHT          55    //照明灯
#define  TYPE_EPS                 56    //应急电源
#define  TYPE_INDICATOR_FLOOR     57    //地埋灯
#define  TYPE_INDICATOR_FLOOR_D   58    //双地埋灯
#define  TYPE_FLOOR               59    //可变楼层
#define  TYPE_DRIVER              60
#define  TYPE_WATER_PAN           61
#define  TYPE_CO_GATEWAY          62    //20230527
#define  TYPE_SYS_TST             63    //自动化测试卡
#define  TYPE_AUTO_INDICATOR      64    //气体灭火手自动指示牌



//#define	 TYPE_GAS_DEVICE          30  //"气体设备",
//#define	 TYPE_GAS_BOTTLE_VALVE    31 //	瓶头阀,
//#define	 TYPE_GAS_BOTTLE_VALVE_LINE    32 //瓶头阀线路,
//#define	 TYPE_GAS_AUTO            33   //自动动作	"自动",
//#define	 TYPE_GAS_AUTO_LINE       34    //"自动线路",
//#define	 TYPE_GAS_STARTUP         35    //"启动",
//#define	 TYPE_GAS_STARTUP_LINE    36    //自动动作	"启动线路",
//#define	 TYPE_GAS_STOP            37    //"停止",
//#define	 TYPE_GAS_STOP_LINE       38  //"停止线路",
//#define	 TYPE_GAS_SPRAY           39  //"喷洒",
//#define	 TYPE_GAS_SPRAY_LINE      40  // 	"喷洒线路",
//#define	 TYPE_GAS_WEIGHTLESS      41//	"失重",
//#define	 TYPE_GAS_WEIGHTLESS_LINE 42//	"失重线路",
//#define	 TYPE_GAS_SOUND           43//      	"分区声光",
//#define	 TYPE_GAS_SOUND_LINE      44//         	"声光线路",
//#define	 TYPE_GAS_LAMP            45   //"放气指示灯",
//#define	 TYPE_GAS_LAMP_LINE       46   //"放气指示灯线",
//#define	 TYPE_GAS_SELECT_VALVE    47//	"选择阀",

//#define	 TYPE_GAS_SELECT_VALVE_LINE  48//	 	"选择阀线路",
//#define  TYPE_GAS_BAK                49//"输出4",
//#define  TYPE_GAS_BAK_LINE           50// 	"输出4线路",
//#define	 TYPE_GAS_DELAY              51//	"气体延时",
//#define  TYPE_GAS_MANUAL             52
//#define  TYPE_GAS_MANUAL_LINE        53

//#define  TYPE_INPUT_LINE    54    //输入线1
//#define  TYPE_OUTPUT_LINE      55          //输出线
//#define  TYPE_FEEDBACK_LINE 56          //反馈线
//#define  TYPE_DIRECT_OUT_LINE      55   //输出线
//#define  TYPE_DIRECT_FEEDBACK_LINE 56   //反馈线

//#define  TYPE_DIRECT_FEEDBACK_LINE 56   //反馈线







////#define   TYPE_INPUT_LINE          0x37    //输入线故障
//#define   ALARM_OUT_ERR            0x3a    //输出线故障
//#define   ALARM_OUT_OPEN           0x3b    //输出断路
//#define   ALARM_OUT_SHORT          0x3c    //输出短路
//#define   ALARM_SMOKE_ERR          0x3d    //烟故障
//#define   ALARM_TEMP_ERR           0x3e    //温故障
//#define   ALARM_GROUND             0x3f    //接地
//#define   ALARM_COM_ERR            0x40    //通讯故障,主要指控制器间的通讯
//#define   ALARM_24V_FAULT          0x41    //24V电源故障
//#define   ALARM_AC_FAULT           0x42   //主电故障
//#define   ALARM_BATTERY_FAULT      0x43   //备电故障
//#define   ALARM_LINE_FAULT         0x44    //线路故障
//
//记录表0x80






#define  MAX_SIO_RECEIVE_LENGTH   82

#define  MAX_SIO_SEND_LENGTH      50



#define RESULT_NCK          0
#define RESULT_OK           1
#define RESULT_ISOLATE      2
#define RESULT_TYPE_ERR     3
//#define RESULT_OK           4

#define   SHARE_LINK_MAX       2000//1024//512
#define   DISPLAY_FAULT_MAX    250

#define PRE_FIRE_MAX        100

struct progstru   //program member define
{
    uint8 Number;
    uint8 Type;


};

struct config_data_stru
{
    uint8 const *StringPt[3];
    uint8 *ConfigPosition;
};


struct type_stru
{
    uint8 Id;
    uint8 Type;
};


//union un_alarm
//{
//    struct stru_share_alarm
//    {
//        uint8 AlarmType;
//        uint8 SensorType;
//        uint8 Channel;
//        uint8 Address;
//        uint16 Block;
//        uint8 Controller;
//        uint8 DeviceType;
//        uint16 Current;
//    }Stru;
//    uint8 Array[10];
//};


union un_alarm_return
{
    struct alarm_stru_p
    {
        uint8  AlarmType;     	//报警类型
        uint8  SensorType;    	//传感器类型
        uint8  Channel;	      	//回路    //电源时，机号和回路共用，分别为5-3，平时，3-5
        uint8  Address;       	//地址
        uint32 SonAddr: 6;		//子地址
        uint32 Month: 4;
        uint32 Day: 5;
        uint32 Hour: 5;
        uint32 Minute: 6;
        uint32 Second: 6;
        uint8 Controller;
        uint8 Status;
    } Stru;
    char Array[10];
};


//union alarm_un_h //20201026
union un_alarm
{
    struct alarm_stru_h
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

//		uint32 Year:6;
//		uint32 Month:4;
//		uint32 Day:5;
//		uint32 Hour:5;
//		uint32 Minute:6;
//		uint32 Second:6;
//		char  Annotate[16];  	 //备注信息
    } Stru;
    char Array[16];
};

//union un_rtc
//{
//    struct stru_rtc
//    {
//        uint32  Year:6;
//        uint32  Month:4;
//        uint32  Day:5;
//        uint32  Hour:5;
//        uint32  Minute:6;
//        uint32  Second:6;
//    }Stru;
//    uint8 Array[4];
//};


struct TimeStr
{
    uint16 SysMsCount;
    uint8 SecondCount;
    uint8 DelaySecondCount;
    uint16 MsCount;
    uint16 BusMsCount;
    uint8 IntervalSecond;

};

struct sys_stru                     //定义系统的各种状态信息
{
    uint16 bFire: 1;                //火警
    uint16 bPreFire: 1;
    uint16 bAuto: 1;                //自动

    uint16 bSoundInterval: 1;
    uint16 bSoundAuto: 1;
    uint16 bUnProgramCheck: 1;
    uint16 bZhengYa: 1;
    uint16 bPaiYan: 1;
    uint16 bXiaoFang: 1;
    uint16 bYingJi: 1;
//    uint16 bDisplayNote:1;
    uint16 bNetMode: 2;

    uint16 Protocol: 3; //20220709

    uint16 bLogin: 1;
    uint16 bLoginEsc: 1;
    uint16 bConfigOk: 1;
    uint16 bRegister: 1;
    uint16 bAlarmBusy: 1;

    uint16  bIntervalEnable: 1;


    uint16 bGasStartup: 1; //20210112
    uint16 bGasShort: 1;
    uint16 bGasBreak: 1;
    uint16 bGasFeedback: 1;
    uint16 bGasLoadOk: 1;
    uint16 IsFast: 1;   //快速采集和慢速切换

//	uint32 ShortMs();
    uint16 GasMs;
    uint16 GasStatusCnt;
    uint8 GasStatus;

    uint8 PreFireTotal;          //首火警总数
    uint8  Version;               //送检版本
    uint8  ActualVersion;        //真实的版本
    uint16 LoopCount;             //用于主循环计数
    uint16 Sensitive;

    uint8 Trait;
    uint8 Status;
    uint8 LedStatus;
    uint16 PatrolTimer;
    uint16 SecondCount;
    uint16 ScreenSecond;
    uint8 ResetMark;
    uint8 OverSecond;
//	uint8 IsolateMonth;
//	uint8 IsolateDay;
//	uint8 IsolateHour;
//	uint8 IsolateMinite;

    uint8 BusRecBuff[MAX_SIO_RECEIVE_LENGTH];
    uint8 BusRecTail;
    uint8 BusRecHead;
    uint8 BusRecCnt;
    uint32 BusRecOutMs;

    uint8 BusSendCnt;
    uint8 BusSendBuff[MAX_SIO_SEND_LENGTH];
    uint8 BusSendLen;
    uint8 BusSendOk;
    uint32 SynTimer;//     用于回路板间同步，确保同时发送
    uint32  MsCount;
    union  un_alarm AlarmBuff[ALARM_BUFF_MAX];


    uint16 AlarmHead;
    uint16 AlarmTail;
//	union un_alarm  DisplayFaultBuff[DISPLAY_FAULT_MAX];
    union un_alarm  ShareLinkBuff[0 + 1];
    union un_alarm  PreFireBuff[PRE_FIRE_MAX];



    uint16 DisplayFaultTail;

    uint16  ShareLinkTail;
    uint16  PreFireTail;


    uint16 SendAlarmTail;//20211027


    uint8 ValueAddr;
    uint8 BusAddress;
    uint8 Type;

    uint8 Brand;//20210907
    uint8 DisplayAskBusy;//20190310 add
    uint8 DisplayBuff[12];//20190310
    uint8 DisplayNote[22];

    uint8 RecChannel;
    uint8 AlarmType;
    uint16 LowGate;
    uint16 HighGate;
    uint8 CloseGate;
    uint8 SmokeGate;
    uint8 TempGate;
    uint8 MethaneGate;
    uint8 IntervalTime;
    uint8 ControllerType;
    uint8 SensorDebug;
//    uint8 LinkMode;
    uint8 AlarmAuto;                 //控制器自动状态
    uint8 Id[6]; //20210907 5 change to 6
//    uint8 GatewayProData[18][128];
    uint8  SynCount;  //
    uint8  IsLogin;
    uint8  IsBroadcast;
    uint8  LoginRoute ;
    uint8  BroadcastRoute ;
    uint16 BroadcastTime;



    union
    {
        struct
        {
            uint32 Year: 6;
            uint32 Month: 4;
            uint32 Day: 5;
            uint32 Hour: 5;
            uint32 Minute: 6;
            uint32 Second: 6;
        } Stru;
        uint8 Buff[4];
    } Time;
//	uint8 TimeBuff[4];  //20210421
    OS_EVENT EventSerialRecOk;
    OS_EVENT EventSerialSendOk;
    OS_EVENT EventDisplayRecOk;
    uint8 BeginLoginSec;
		uint8 NeedFourSensorMode;   //四探测器模式
		struct 
    {
			  uint8 channel;
			  uint8 address;
			  uint8 ave;
			  uint8 check;
    }FourSensor[MULT_SENSOR_SUM];    //四探测器的缓冲区，顺序存放四个探测器的回路和地址；
		uint8 FourSensorFireBegin;   //四探测器开始报警时间
		
		
		

};


void SendAnswer(uint8 result, uint8 cmd);


uint8 MBusControlModuleByAddress(uint8 addr, uint8 channel, uint8 dat);

extern void MBusRecordBusDevice(uint8 channel);
extern void MBusRecordTaxis(uint8 channel);
//extern struct BusStr Bus[];
//extern struct RrecordStru SensorRecord[];
//extern uint8 RecordOneSensor(uint8 channel);
//extern uint8 GetAddressAddRecord(uint8 channel);
extern void SetRtcTimer(void);
extern void MBusBusPatrol(uint8 channel );
extern uint8 MBusSetSensorLed(uint8 addr, uint8 sta, uint8 channel);
extern uint8 SecondOver(uint8 sec, uint8 seclen);
extern  void AdcConfig(void);

//
#define   SYN_SEND_MS                 12
#define   SYN_PATROL_SHORT_MS         25

#define   SYN_LOGIN_MS                (SYN_PATROL_SHORT_MS*5)


#define   SYN_TOTAL_MS                (SYN_LOGIN_MS+SYN_PATROL_SHORT_MS)





