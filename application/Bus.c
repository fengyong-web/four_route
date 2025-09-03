


#include <stdio.h>
#include "Bus.h"
#include "System.h"
#include "RTOS.h"

#include "bsp.h"
#include "bsp_time.h"
#include "bus_hardware.h"
#include "brand.h"
extern uint16 GetCRC(uint8 data[], uint16 len);
uint8_t ResetStatus[LOOP_MAX] __attribute__((section("NO_INIT"), zero_init)); ///< 非0初始化
extern struct config_stru Config;
//struct BusStr   Bus[LOOP_MAX] __attribute__((section(".arm.__at_0x1fff8000")));
struct BusStr   Bus[LOOP_MAX];// __attribute__((section(".arm.__at_0x20000000")));

volatile  int    null_ram  __attribute__((section(".arm.__at_1ffffffc")));

//uint8 BusCombineLogic[CMOBINE_LOGIC_MAX][32];    //20170922

struct  LineStatusStru   LineStatus;

#define  TEST_CHANNEL   0

//struct RrecordStru SensorRecord[ADDR_MAX];
struct data_stru SensorAttribute[LOOP_MAX][ADDR_MAX];// __attribute__ ((section ("RW_IRAM2"), zero_init));
extern const uint8 ReturnCurrentTab[8];
extern  union prog_union Prog;
void MBusPrepareData(uint8 addr, uint8 channel);
extern struct TimeStru RtcTimer;
//extern struct input_stru Input;
extern struct TimeStr Timer;
extern void UpdataIsolateTime(uint8 addr);
//extern uint8 I2CReadBytes (uint8 sla,uint32 suba,uint8 *s, uint16 num);
extern struct tail_head_stru History;
void MBusCheckComFault(uint8 addr, uint8 channel);
extern void FeedWatchDog(void);
void MBusPrepareCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel);

//struct type_stru const AlarmMapBuff[] =
//{
//    {0,  ALARM_NO         },       //0     // 未知类型报警
//    {1,  ALARM_FIRE       },       //1     // 火警
//    {2,  ALARM_SUPERVISE  },       //2     // 监管
//    {3,  ALARM_PRE_FIRE   },       //3     // 预警
//    {4,  ALARM_ACT        },       //4     // 启动
//    {5,  ALARM_FEEDBACK   },       //5     // 反馈
//    {6,  ALARM_STOP       },       //6     // 停止
//    {7,  ALARM_FAULT      },       //7     // 故障
//    {8,  ALARM_COM_FAULT  },       //8     // 通讯故障
//    {9,  ALARM_RESET      },       //9     // 老化
//    {10, ALARM_SENSOR_ERR },      //10     // 传感故障
//    {11, ALARM_TYPE_ERR   },       //11     // 类型错
//    {12, ALARM_UNPROG     },       //12     // 未编
//    {13, ALARM_ISOLATE    },       //13     // 屏蔽
//    {14, ALARM_SHORT      },       //14     // 短路
//    {15, ALARM_BREAK      },       //15
//    {16, ALARM_DELAY      },       //16
//    {17, ALARM_INPUT_LINE_FAULT  },//17
//    {18, ALARM_OUTPUT_LINE_FAULT },//18
//    {19, ALARM_24V_FAULT         },//19
//    {20, ALARM_AC_FAULT          },//20
//    {21, ALARM_BATTERY_FAULT     },//21
//    {22, ALARM_BUS_FAULT         },//22
//    {23, ALARM_LIGHT_ERR         },//45
//    {24, ALARM_EMERGENCY         },//46
//    {25, ALARM_CHARGE            },//47应急电源
//
//
//};
struct type_stru const EpsAlarmMapBuff[] =
{
    {0,  ALARM_NO           },       //0     //
    {1,  ALARM_ACT          },       //1     //
    {2,  ALARM_FEEDBACK     },       //2     //
    {3,  ALARM_FAULT        },       //3     //
    {4,  ALARM_RESET        },       //4     //
    {5,  ALARM_TYPE_ERR     },       //5     //
    {6,  ALARM_UNPROG       },       //6     //
    {7,  ALARM_ISOLATE      },       //7     //
    {8,  ALARM_SHORT        },       //8     //
    {9,  ALARM_BREAK        },       //9     //
    {10, ALARM_AC_FAULT     },       //10    //
    {11, ALARM_BATTERY_FAULT},       //11    //
    {12, ALARM_BUS_FAULT    },       //12    //
    {13, ALARM_LIGHT_ERR    },       //13    //
    {14, ALARM_EMERGENCY    },       //14    //
    {15, ALARM_CHARGE       },       //15

};

struct type_stru const EpsSensorMapBuff[] =
{
    {0,  TYPE_NO                },    // 未知
    {1,  TYPE_INDICATOR_LIGHT   },    //指示灯
    {2,  TYPE_INDICATOR_LIGHT_D },    //双指示灯
    {3,  TYPE_FLOODLIGHT        },    //照明灯
    {4,  TYPE_EPS               },    //应急电源
    {5,  TYPE_INDICATOR_FLOOR   },    //地埋灯
    {6,  TYPE_INDICATOR_FLOOR_D },    //双地埋灯
    {7,  TYPE_FLOOR             },    //楼层灯
    {8,  TYPE_OUTPUT            },    //
    {9,  TYPE_INPUT             },    //楼层灯
    {10, TYPE_DRIVER            },    //楼层灯

};
// ********************************************************************
// *  函数名：      BusOutEnable
// *  创建日期：    2014年11月17日
// *  函数功能：    总线输出始能,低有效
// *  修改日期：    2014年11月17日
// *  输入参数：    uint8 channel,onoff
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusOutEnable(uint8 on_off, uint8 channel, uint8 mode)
{
    if(3 == mode)//20231027
    {
//        if (on_off == 1)
//        {
//            BUS1_EN_ENABLE();
//            BUS2_EN_ENABLE();
//        }
//        else if (on_off == 0)
//        {
//            BUS1_EN_DISABLE();
//            BUS2_EN_DISABLE();
//        }
    }
    else
    {
        if (0 == channel)
        {
            if (on_off == 1)         {
                CH1_ENABLE();
            }
            else if (on_off == 0)    {
                CH1_DISABLE()
            };
        }
        if (1 == channel)
        {
            if (on_off == 1)         {
                CH2_ENABLE();
            }
            else if (on_off == 0)    {
                CH2_DISABLE();
            }
        }
        if (2 == channel)
        {
            if (on_off == 1)         {
                CH3_ENABLE();
            }
            else if (on_off == 0)    {
                CH3_DISABLE();
            }
        }
        if (3 == channel)
        {
            if (on_off == 1)         {
                CH4_ENABLE();
            }
            else if (on_off == 0)    {
                CH4_DISABLE();
            }
        }

    }
}

uint8 GetBuilding(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.Building;
}
uint16 GetFireZone(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.FireZone;
}
uint8 GetUnit(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.Unit;
}
uint8 GetFloor(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.Floor;
}
uint8 GetSmokeZone(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.SmokeZone;
}
uint16 GetTwinZone(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.Device.Module.TwinZone;
}
uint16 GetSpyZone(uint8 channel, uint8 address)
{
    return Bus[channel].ProgData[address].Stru.Device.Module.SpyZone;
}





uint16_t Adc2GetConvertVal(uint8_t channel);//20230305



uint8 OutCmd;
void  MBusOut1(void )
{
    if(OutCmd == MBUS_HIGH)
    {
        CH1_HIGH_OUT();
    }
    else if(OutCmd == MBUS_LOW)
    {
        CH1_LOW_OUT();

    }


}

void  MBusOut2(void)
{
    if(OutCmd == MBUS_HIGH) 	      {
        CH2_HIGH_OUT();
    }
    else if(OutCmd == MBUS_LOW)	  {
        CH2_LOW_OUT();
    }

}
void  MBusOut3(void)
{
    if(OutCmd == MBUS_HIGH) 	      {
        CH3_HIGH_OUT();
    }
    else if(OutCmd == MBUS_LOW)	  {
        CH3_LOW_OUT();
    }

}
void  MBusOut4(void)
{
    if(OutCmd == MBUS_HIGH) 	      {
        CH4_HIGH_OUT();
    }
    else if(OutCmd == MBUS_LOW)	  {
        CH4_LOW_OUT();
    }

}


typedef void (*function_void_t)(void);
const function_void_t MBusFuncPrt[LOOP_MAX] = {
    MBusOut1,
    MBusOut2,
    MBusOut3,
    MBusOut4,


};







void MBusOutput(uint8 cmd, uint8 channel, uint8 mode)
{

    if(3 == mode)//20231027
    {
    }
    else
    {
        OutCmd = cmd;
        MBusFuncPrt[channel]();
        //设置是否可以采样电流
        if(cmd == MBUS_LOW)
            LineStatus.HighCount[channel] = 0xffffffff;
        else  LineStatus.HighCount[channel] = 0;

    }
}



#define   OVER_RETURN_GATE   1500
#define   LOW_RETURN_GATE   50
#define   RETURN_GATE       130//((930-230)/2)

int error[8];
extern uint8  test_cmd;

//处理8位
void BusRecDeal(uint8 channel)
{
    uint8 i;
    uint8 cnt = 0;
//	uint16 gate = 0; //20231211
    error[channel] = 0x55;

    if(channel >= LOOP_MAX)
    {
        channel = LOOP_MAX - 1;
    }


    for(i = 0; i < MAX_BUS_REC; i++)
    {
        Bus[channel].RecArray[i] = m_ReturnValue[ (uint8)( Bus[channel].BeginAdCount + i)][channel] ;
        Bus[channel].RecArrayVoltage[i] = m_OutVoltage[ (uint8)( Bus[channel].BeginAdCount + i)][channel] ;
    }
    if(channel == 0 )
    {
        if(test_cmd == CMD_BUSM_QUERY_ID1)
            test_cmd = CMD_BUSM_QUERY_ID1;

    }



    //100微秒内检测初始电流
    cnt = 0;

    for(i = 0; i <= 5 * 2; i++)
    {
        if(Bus[channel].RecArray[i] >= LOW_RETURN_GATE)//== 0)
        {
            cnt++;
            Bus[channel].Gate += Bus[channel].RecArray[i];
        }
    }
    //计算门限的平均值，如果低电平小于40微秒，说明外面可能有短路，故障
    //实际门限是高电平减去0.6伏，感觉有点太小了
    if(cnt)
    {
        Bus[channel].Gate /= cnt;//20231211
        Bus[channel].Gate += RETURN_GATE;
    }



    //240微秒处检测是否有低电平

    cnt = 0;

    uint8 find = 0;
    for(i = 5 * 2; i <= 12 * 2; i++)
    {
        if(  Bus[channel].RecArray[i]  > Bus[channel].RecArray[i - 3] + 100
                && Bus[channel].RecArray[i - 1]  > Bus[channel].RecArray[i - 3] + 50
                && Bus[channel].RecArray[i - 2]  > Bus[channel].RecArray[i - 3] + 30)
        {
            Bus[channel].BeginLowCnt = i - 3;
            find = 1;
            break;
        }
    }
    //低电平的时间小于60微秒，故障
    if(!find)
    {

        if(channel == 0 )
        {
            if(test_cmd == CMD_BUSM_QUERY_ID1)
                test_cmd = CMD_BUSM_QUERY_ID1;

        }

        CloseTimer(channel);
        Bus[channel].ReceiveOk = 0;
        Bus[channel].BroadcastErr = 1;


        Bus[channel].RecPlus = 0;
        MBusOutEnable(ON, channel, System.bNetMode); //20211123
        MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20211123
        OS_EVENT_Set(&Bus[channel].EventReceiveOk);
        if(Bus[channel].LoopErrCnt++ > LOOP_ERR_MAX)
        {
            Bus[channel].LoopErrCnt = LOOP_ERR_MAX;
        }
        error[channel] = 0x58;
        if( channel == TEST_CHANNEL )
            error[channel] = 1;
        return ;
    }

    else
    {
        //接收正常,后面是判断宽度
        Bus[channel].RecPatrolOk = 1;
        Bus[channel].HighCurrent = (Bus[channel].RecArray[20] + Bus[channel].RecArray[21] + Bus[channel].RecArray[22]) / 3;
        Bus[channel].LowVoltage =  (Bus[channel].RecArrayVoltage[20] + Bus[channel].RecArrayVoltage[21] + Bus[channel].RecArrayVoltage[22]) / 3;
    }
    //判断宽度
    //结束，错误


    cnt = 0;
    for(i = 22; i <= MAX_BUS_REC; i++)
    {
        uint16 dat1, dat2, dat3, dat4, high;
        uint16 vdat1, vdat2, vdat3, vdat4, low;


        dat1 = Bus[channel].RecArray[i];
        dat2 = Bus[channel].RecArray[i - 1];
        dat3 = Bus[channel].RecArray[i - 2];
        dat4 = Bus[channel].RecArray[i - 3];
        high = Bus[channel].HighCurrent ;

        vdat1 = Bus[channel].RecArrayVoltage[i];
        vdat2 = Bus[channel].RecArrayVoltage[i - 1];
        vdat3 = Bus[channel].RecArrayVoltage[i - 2];
        vdat4 = Bus[channel].RecArrayVoltage[i - 3];
        low = Bus[channel].LowVoltage ;


        //找到电流下降点或者电压升高点
        if( (dat1 + 80  < high    &&  dat2 + 60 < high     && dat3 + 40 < high     &&  dat4 + 30 < high  )
                || (vdat1    > low + 50  &&  vdat2    > low + 40   && vdat3    > low + 30   &&  vdat4   > low + 20))
        {
            cnt = i - Bus[channel].BeginLowCnt - 3;
            break;
        }



    }
    if(cnt > 4 * 2 && cnt  < 30 * 2)
    {

        if(cnt <= 11 * 2) //20231209 change
        {
            Bus[channel].RecPlus = 0;
        }
        else   //1
        {
            Bus[channel].RecPlus = 1;
            if(channel == 0 )
            {
                if(test_cmd == CMD_BUSM_QUERY_ID1)
                    test_cmd = CMD_BUSM_QUERY_ID1;

            }



        }
        CloseTimer(channel);
        Bus[channel].ReceiveOk = 1;
        Bus[channel].LoopErrCnt = 0;  //20190306

        MBusOutEnable(ON, channel, System.bNetMode); //20211123
        MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20211123
        OS_EVENT_Set(&Bus[channel].EventReceiveOk);
        if( channel == TEST_CHANNEL  )

            error[channel] = 0x56;
        return ;


    }
    if(cnt <= 4 * 2) {
        //高电平小于80微秒
        if(channel == 0 )
        {
            if(test_cmd == CMD_BUSM_QUERY_ID1)
                test_cmd = CMD_BUSM_QUERY_ID1;

        }

        CloseTimer(channel);
        Bus[channel].ReceiveOk = 0;
        Bus[channel].RecPlus = 0x55;
        MBusOutEnable(ON, channel, System.bNetMode); //20211123
        MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20211123
        OS_EVENT_Set(&Bus[channel].EventReceiveOk);
        if(Bus[channel].LoopErrCnt++ > LOOP_ERR_MAX)
        {
            Bus[channel].LoopErrCnt = LOOP_ERR_MAX;
        }
        return;
    }
    error[channel] = 0x59;

    if( channel == TEST_CHANNEL )
        error[channel] = 3;

}


//在中断中判断短路
void CheckShortInt(void)
{
    uint32 current;


    uint16 RealVoltage;
    uint16 AveVoltage;
    uint16 DecVoltage;


    OS_EnterNestableInterrupt();
    for(int j = 0; j < LOOP_MAX; j++)
    {
        current = GetCurrent(j);


        RealVoltage = GetVoltage(j);
        AveVoltage  = GetAveVoltage(j);
        if(RealVoltage < AveVoltage)
            DecVoltage = AveVoltage - RealVoltage;
        else DecVoltage = 0;


        //电压低于10伏
#define  SHORT_AVE_COUNT		5
        if(current > 1000 && DecVoltage > 1000  || RealVoltage < 10000)
        {

#define  SHORT_CURRENT_GATE  10     //毫安
#define  SHORT_VOLTAGE_GATE  10   //毫伏

            //计算电流是否在减小，如果电流减小，就不报短路,电压在升高也不报
            if(  current + SHORT_CURRENT_GATE > LineStatus.m_ShortOldCurrent[j]
                    && RealVoltage + SHORT_VOLTAGE_GATE  <  LineStatus.m_ShortOldVoltage[j]							)
            {
                if(++Bus[j].ShortCnt > 50)
                {
                    Bus[j].IOverLoadCnt = 0;
                    Bus[j].Energy = 0;
                    Bus[j].ShortCnt = 0;
                    Bus[j].IsShort = 1;
//                   MBusOutEnable(OFF, j, 2);
                    MBusOutput(MBUS_LOW, j, 2);
                    MBusMatchEnable(OFF, j);
                }
            }
            else
            {

            }
        }
        else
        {
            Bus[j].ShortCnt = 0;
            LineStatus.m_ShortCurrentCount[j] = 0;
            LineStatus.m_ShortCurrentSum[j] = 0;
            LineStatus.m_ShortVoltageCount[j] = 0;
            LineStatus.m_ShortVoltageSum[j] = 0;
        }
        //备份上次数据
        LineStatus.m_ShortOldVoltage[j] = RealVoltage;
        LineStatus.m_ShortOldCurrent[j] = current;


    }
    OS_LeaveNestableInterrupt();


}

//已经启动，并且没有反馈
uint8 IsActedModuleAndNoFeedback(uint8 channel, uint8 addr)
{
    if(SensorAttribute[channel][addr].Sensor.Module.bOutAct == 1 && SensorAttribute[channel][addr].Sensor.Module.bInputAct == 0)
        return 1;
    else return 0;

}

//启动所有已经启动过的模块
uint8 MBusControlAllModuleActed(uint8 channel)
{
    uint8  i;

    for(i = 0; i < ADDR_MAX; i++)
    {
        if(     SensorAttribute[channel][i].SensorType != TYPE_OUTPUT
                && SensorAttribute[channel][i].SensorType != TYPE_INOUTPUT
                && SensorAttribute[channel][i].SensorType != TYPE_SOUND_LIGHT )
            continue;
        if(IsActedModuleAndNoFeedback(channel, i)   )
        {
            if(MBusControlModuleByAddress(channel, i + 1, 1) == OK )
                continue;
            //如果没有启动，再启动一次
            MBusControlModuleByAddress(channel, i + 1, 1);

        }
    }

    return OK;

}



uint8 CheckBusShortHoop(void);//20231027 add
uint8 CheckBusShort(uint8 channel)
{
    uint32 current;
    if(System.bNetMode == 3)  //20231027
    {
        return CheckBusShortHoop();
    }

    if(Bus[channel].IsShort)
    {
        Bus[channel].IsShort = 0;
        Bus[channel].IOverLoadCnt = 0;
        Bus[channel].Energy = 0;
        Bus[channel].PatrolEnergy = 0;
        if(Bus[channel].LoopShort == 0)
        {
            Bus[channel].LoopShort = 1;
            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
        }
        MBusOutEnable(ON, channel, System.bNetMode);
        MBusOutput(MBUS_LOW, channel, System.bNetMode);
        OS_Delay(5000);
        Bus[channel].ShortCnt = 0;

//        PreCharge(channel, 20);


        if(Bus[channel].IsShort)
        {
            Bus[channel].ShortCnt = 0;
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        current = GetCurrent(channel);
        if(current < 2000)
        {
            if(Bus[channel].Energy > 2)
            {
                Bus[channel].Energy -= 2;
            }
        }

        if(Bus[channel].LoopErrCnt >= LOOP_ERR_MAX)
        {

            if(current > 500)//380
            {
                if(current > 5000)
                {
                    Bus[channel].OverLoadCnt = 100;
                }
                else if(current > 4000)
                {
                    Bus[channel].OverLoadCnt += 80;
                }
                else if(current > 3000)
                {
                    Bus[channel].OverLoadCnt += 50;
                }
                else if(current > 2000)
                {
                    Bus[channel].OverLoadCnt += 20;
                }

                if(Bus[channel].OverLoadCnt++ >= 200)
                {
                    if(Bus[channel].LoopShort == 0 && Bus[channel].ShortTimesPower > 0)
                    {
                        Bus[channel].LoopShort = 1;
                        NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
                    }
                    Bus[channel].ShortTimesPower++;
                    Bus[channel].OverLoadCnt = 300;
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(25);
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
                    OS_Delay(10);//                    PreCharge(channel, 10);
                    return 0;
                }
            }
            else
            {
                if(Bus[channel].OverLoadCnt > 0)
                {
                    Bus[channel].OverLoadCnt--;
                }
                if(Bus[channel].LoopShort)
                {
                    Bus[channel].LoopShort = 0;
                    NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 0);
                    //启动以前启动过的模块
                    MBusControlAllModuleActed(channel);
                }
            }

        }
        else
        {
            if(current > 2500)
            {
                if(current > 5000)
                {
                    Bus[channel].OverLoadCnt += 100;
                }
                else if(current > 4000)
                {
                    Bus[channel].OverLoadCnt += 80;
                }
                else if(current > 3000)
                {
                    Bus[channel].OverLoadCnt += 50;
                }
                if(Bus[channel].OverLoadCnt++ >= 200)
                {
                    if(Bus[channel].LoopShort == 0 && Bus[channel].ShortTimesPower > 0)
                    {
                        Bus[channel].LoopShort = 1;
                        NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
                    }
                    Bus[channel].ShortTimesPower++;

                    Bus[channel].OverLoadCnt = 300;
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(25);
                    return 0;
                }
            }
            else
            {
                if(Bus[channel].OverLoadCnt > 0)
                {
                    Bus[channel].OverLoadCnt--;
                }
                else
                {
                    Bus[channel].ShortTimesPower = 0;

                    if(Bus[channel].LoopShort)
                    {
                        Bus[channel].LoopShort = 0;
                        NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 0);
                        //启动以前启动过的模块
                        MBusControlAllModuleActed(channel);
                    }
                }
            }
        }

    }
    return 0;
}



uint8 CheckBusShortHoop(void)//20231027 add
{
    uint32 current;
    uint8 channel;
    for(channel = 0; channel < 2; channel ++)
    {
        if(Bus[channel].IsShort)
        {
            Bus[channel].IsShort = 0;
            Bus[channel].IOverLoadCnt = 0;
            Bus[channel].Energy = 0;
            Bus[channel].PatrolEnergy = 0;
            if(Bus[channel].LoopShort == 0)
            {
                Bus[channel].LoopShort = 1;
                NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
            }
            MBusOutEnable(ON, channel, 2);
            MBusOutput(MBUS_LOW, channel, 2);
            OS_Delay(1000);
            Bus[channel].ShortCnt = 0;
            PreCharge(channel, 20);

            if(Bus[channel].IsShort)
            {
                Bus[channel].ShortCnt = 0;
//				return 1;
                continue;
            }
            else
            {
//				return 0;
            }
        }
        else
        {
            current = GetCurrent(channel);
            if(current < 2000)
            {
                if(Bus[channel].Energy > 2)
                {
                    Bus[channel].Energy -= 2;
                }
            }
            if(Bus[channel].LoopErrCnt >= LOOP_ERR_MAX)
            {
                if(current > 500)//380
                {
                    if(current > 5000)
                    {
                        Bus[channel].OverLoadCnt = 100;
                    }
                    else if(current > 4000)
                    {
                        Bus[channel].OverLoadCnt += 80;
                    }
                    else if(current > 3000)
                    {
                        Bus[channel].OverLoadCnt += 50;
                    }
                    else if(current > 2000)
                    {
                        Bus[channel].OverLoadCnt += 20;
                    }

                    if(Bus[channel].OverLoadCnt++ >= 200)
                    {
                        if(Bus[channel].LoopShort == 0)
                        {
                            Bus[channel].LoopShort = 1;
                            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
                        }
                        Bus[channel].OverLoadCnt = 300;
                        MBusOutEnable(ON, channel, 2);
                        MBusOutput(MBUS_LOW, channel, 2);
                        OS_Delay(2000);
//                        PreCharge(channel, 10);
//                        MBusOutEnable(ON, channel, 2);
//                        MBusOutput(MBUS_HIGH, channel, 2);
//                        OS_Delay(10);
//						return 0;
                    }
                }
                else
                {
                    if(Bus[channel].OverLoadCnt > 0)
                    {
                        Bus[channel].OverLoadCnt--;
                    }
                    if(Bus[channel].LoopShort)
                    {
                        Bus[channel].LoopShort = 0;
                        NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 0);
                        //启动以前启动过的模块
                        MBusControlAllModuleActed(channel);
                    }
                }

            }
            else
            {
                if(current > 2500)
                {
                    if(current > 5000)
                    {
                        Bus[channel].OverLoadCnt += 100;
                    }
                    else if(current > 4000)
                    {
                        Bus[channel].OverLoadCnt += 80;
                    }
                    else if(current > 3000)
                    {
                        Bus[channel].OverLoadCnt += 50;
                    }
                    if(Bus[channel].OverLoadCnt++ >= 200)
                    {
                        if(Bus[channel].LoopShort == 0)
                        {
                            Bus[channel].LoopShort = 1;
                            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 1);
                        }
                        Bus[channel].OverLoadCnt = 300;
                        MBusOutEnable(ON, channel, 2);
                        MBusOutput(MBUS_LOW, channel, 2);
                        OS_Delay(2000);
//                        PreCharge(channel, 10);

//                        MBusOutEnable(ON, channel, 2);
//                        MBusOutput(MBUS_HIGH, channel, 2);
//                        OS_Delay(10);
//						return 0;
                    }
                }
                else
                {
                    if(Bus[channel].OverLoadCnt > 0)
                    {
                        Bus[channel].OverLoadCnt--;
                    }
                    else
                    {
                        if(Bus[channel].LoopShort)
                        {
                            Bus[channel].LoopShort = 0;
                            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_SHORT, TYPE_BUS, 0);
                            //启动以前启动过的模块
                            MBusControlAllModuleActed(channel);
                        }
                    }
                }

            }
//			return 0;
        }

    }
    if(Bus[0].IsShort && Bus[0].IsShort)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

// ********************************************************************
// *  函数名：      SetZnSendBuff
// *  创建日期：    2014年11月25日
// *  函数功能：    设置1位要发送的数据
// *  修改日期：    2014年12月10日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusSetBuffStart(uint8 channel)
{
    Bus[channel].Verify = 0;
    Bus[channel].BuffCnt = 0;
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}
// ********************************************************************
// *  函数名：      SetZnSendBuff
// *  创建日期：    2014年11月25日
// *  函数功能：    设置1位要发送的数据
// *  修改日期：    2014年12月10日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusSetBuffBit(uint8 i, uint8 channel)
{
    if(i & 1)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_SEND1_WIDTH;
    }
    else
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_SEND0_WIDTH;
    }
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}



// ********************************************************************
// *  函数名：      SetZnBuffByte
// *  创建日期：    2014年11月18日
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2014年11月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusSetBuffByte(uint8 byte, uint8 channel)
{
    uint8 i;
    uint16 bak;
    Bus[channel].Verify += byte;
    bak = byte;
    bak &= 0xff;
    for(i = 0; i < 8; i++)
    {
        bak = bak << 1;
        byte = bak / 256; ///0xff;
        MBusSetBuffBit( byte & 0x01, channel);
    }
    return;
}

// ********************************************************************
// *  函数名：      MBusSetBuffCmd
// *  创建日期：    2014年11月18日
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2014年11月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusSetBuffCmd(uint8 cmd, uint8 channel)
{
    uint8 i;
    uint16 bak;
    uint8 verify = 0;
    cmd <<= 2;
    Bus[channel].Verify += cmd;
    bak = cmd;
    bak &= 0xff;
    for(i = 0; i < 6; i++)
    {
        bak = bak << 1;
        cmd = bak / 256; //0xff;
        MBusSetBuffBit( cmd & 0x01, channel);
    }
    bak = Bus[channel].Verify;
    bak &= 0xff;
    Bus[channel].Verify = 0;
    for(i = 0; i < 4; i++)
    {
        bak <<= 2;
        verify = bak / 256; //0xff;
        Bus[channel].Verify += verify;
    }
    MBusSetBuffBit( (Bus[channel].Verify & 0x02) ? 1 : 0, channel);
    MBusSetBuffBit( (Bus[channel].Verify & 0x01) ? 1 : 0, channel);
    return;
}




// ********************************************************************
// *  函数名：      SetBroadcastCmd
// *  创建日期：    2014年11月25日
// *  函数功能：    设置要发送的命令数据
// *  修改日期：    2017年09月20日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************

void MBusSetBusCommand(uint8 address, uint8 buff[], uint8 cmd, uint8 channel)
{
    uint8 i;
    union
    {
        uint8 byte[2];
        struct
        {
            uint16 ActBit: 1; //0
            uint16 ActType: 2;
            uint16 Channel: 5; //????
            uint16 Address: 8;
        } stru;
    } con;
    Bus[channel].Address = address;   //20170926
    Bus[channel].BuffCnt = 0;                 //清
    Bus[channel].Verify = 0;
    Bus[channel].BroadcastCnt = 0;
    Bus[channel].NeedBroadcast = 0;
    Bus[channel].BroadcastTotal = 0;
    Bus[channel].ValidVerify = 0;
    Bus[channel].PulseWidth = 0;
    Bus[channel].BroadcastErr = 0;
    Bus[channel].BroadcastErr = 0;
    Bus[channel].ReceiveCount = 0;
    Bus[channel].ReceiveOk = 0;

    MBusSetBuffStart(channel);       //add start
    switch(cmd)
    {
    case CMD_BUSM_PATROL:
        MBusSetBuffByte(address, channel);
        break;
    case CMD_BUSM_RETURN_VALUE1:
        MBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE2:
        MBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE3:
        MBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 12;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE4:
        MBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 16;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_MEMORY:
        MBusSetBuffByte(address, channel);
        MBusSetBuffByte(buff[0], channel);
        Bus[channel].BroadcastTotal = 8 * (buff[0] >> 6);
        Bus[channel].NeedBroadcast = 1;
        break;

    case CMD_BUSM_SET_VALUE:                     //need broadcast ?
    case CMD_BUSM_SET_LED:
        MBusSetBuffByte(address, channel);
        MBusSetBuffByte(buff[0], channel);
        for(i = 0; i < (buff[0] >> 6); i++)
        {
            MBusSetBuffByte(buff[1 + i], channel);
        }
        break;
    case CMD_BUSM_CONTROL:
        MBusSetBuffByte(address, channel);
        i = buff[0] & 0x0f;
        MBusSetBuffByte(i + ((~i) << 4), channel);
        Bus[channel].ValidVerify = 1;
        Bus[channel].ValidBuff[0] = buff[0] & 0x0f;
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_LINKAGE://20201217 add
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 2; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        Bus[channel].ValidVerify = 1;
        con.byte[0] = buff[0];
        con.byte[1] = buff[1];
        Bus[channel].ValidBuff[0] = (con.stru.ActBit << 3) + (con.stru.ActType << 1) + ((con.stru.ActType + con.stru.ActBit) & 1);
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_DISPLAY_SEND_ALARM:
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        if(System.Brand != BRAND_SC)
        {
            Bus[channel].BroadcastTotal = 8;//20211112
            Bus[channel].NeedBroadcast = 1;
        }
        break;
    case CMD_BUSM_DISPLAY_NOTE1:
    case CMD_BUSM_DISPLAY_NOTE2:
    case CMD_BUSM_DISPLAY_NOTE3:
    case CMD_BUSM_DISPLAY_NOTE4:
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 5; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_SEND_TIME:
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        break;
//		case CMD_BUSM_SEND_ALARM:
//			MBusSetBuffByte(address,channel);
//            for(i = 0;i < 4;i++)
//            {
//                MBusSetBuffByte(buff[i],channel);
//            }
//            Bus[channel].BroadcastTotal = 8;
//            Bus[channel].NeedBroadcast = 1;
//			break;
    case CMD_BUSM_SET_PROG:  //20201031
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 9; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        break;


    case CMD_BUSM_QUERY_HISTORY:   //20210405
        Bus[channel].BroadcastCnt = 0;
        Bus[channel].BroadcastTotal = 32;
        Bus[channel].NeedBroadcast = 1;
        MBusSetBuffByte(address, channel);
        for(i = 0; i < 2; i++)
        {
            MBusSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_QUERY_ALARM:
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_QUERY_ID1:
        Bus[channel].BroadcastCnt = 0;
        if(System.Brand == BRAND_SC)   //20210907
        {
            Bus[channel].BroadcastTotal = 24;
        }
        else
        {
            Bus[channel].BroadcastTotal = 32;
        }
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_QUERY_ID2:
        if(System.Brand == BRAND_SC)   //20210907
        {
            for(i = 0; i < 3; i++)
            {
                MBusSetBuffByte(buff[i], channel);
            }
        }
        else
        {
            for(i = 0; i < 4; i++)
            {
                MBusSetBuffByte(buff[i], channel);
            }
        }
        Bus[channel].BroadcastTotal = 24;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_INFORM_LOGIN:
        break;
    case CMD_BUSM_LEARN:

    case CMD_BUSM_RESET:
    case CMD_BUSM_MUTE:
        ;
    case CMD_BUSM_CLEAR_ALARM:
        MBusSetBuffByte(address, channel); //20230916 -20231028 buff->addr
        break;

    case CMD_BUSM_ADJUST:
    case CMD_BUSM_INTERVAL:
        i = buff[0] & 0x0f;
        MBusSetBuffByte(i + ((~i) << 4), channel);
        break;
    case CMD_BUSM_SET_ADDRESS:
        if(System.Brand == BRAND_SC)   //20210907
        {
            buff[5] = buff[6];  //20210913
            for(i = 0; i < 6; i++)
            {
                MBusSetBuffByte(buff[i], channel);
            }
        }
        else
        {
            for(i = 0; i < 7; i++)
            {
                MBusSetBuffByte(buff[i], channel);
            }
        }
        Bus[channel].ValidBuff[0] = buff[6];
        Bus[channel].ValidVerify = 1;
        Bus[channel].NeedBroadcast = 1;
        Bus[channel].BroadcastTotal = 8;
        break;
    default:
        MBusSetBuffByte(address, channel);
        cmd = CMD_BUSM_PATROL;
        break;
    }
    MBusSetBuffCmd(cmd, channel);
    Bus[channel].SendLength = Bus[channel].BuffCnt + 1;
}

//以下为Ghed总线



void GBusSetBuffStart(uint8 channel)
{
    Bus[channel].Verify = 0;
    Bus[channel].BuffCnt = 0;
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}
void GBusSetBuffBit(uint8 i, uint8 channel)
{
    i &= 0x03;
    if(i == 0)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = GBUS_SEND0_WIDTH;
    }
    else if(i == 1)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = GBUS_SEND1_WIDTH;
    }
    else if(i == 2)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = GBUS_SEND2_WIDTH;
    }
    else if(i == 3)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = GBUS_SEND3_WIDTH;
    }
    else
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = GBUS_SEND0_WIDTH;
    }
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}



// ********************************************************************
// *  函数名：      SetZnBuffByte
// *  创建日期：    2014年11月18日
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2014年11月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void GBusSetBuffByte(uint8 byte, uint8 channel)
{
    uint8 i;
    uint16 bak;
    Bus[channel].Verify += byte;
    bak = byte;
    bak &= 0xff;
    for(i = 0; i < 4; i++)
    {
        bak = bak << 2;
        byte = bak / 256;
        GBusSetBuffBit( byte & 0x03, channel); //20211111
    }
    return;
}



// ********************************************************************
// *  函数名：      MBusSetBuffCmd
// *  创建日期：    2021年10月18日
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2021年10月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void GBusSetBuffCmd(uint8 cmd, uint8 channel, uint8 version)
{
    uint8 i;
    uint8 dat;
    uint16 bak;
    uint8 verify = 0;
    version &= 0x07;
    switch(version)
    {
    case 0:
        dat = ~(cmd + 0);
        break;
    case 1:
        dat = ~(cmd + 1);
        break;
    case 2:
        dat = ~(cmd + 2);
        break;
    case 3:
        dat = ~(cmd + 3);
        break;
    case 4:
        dat = ~(cmd + 0);
        break;
    case 5:
        dat = ~(cmd + 1);
        break;
    case 6:
        dat = ~(cmd + 2);
        break;
    case 7:
        dat = ~(cmd + 3);
        break;
    default:
        dat = ~(cmd + 0);
        break;
    }
    bak = (dat << 2) + (version >> 1);
    Bus[channel].Verify += bak;
    bak &= 0xff;
    for(i = 0; i < 3; i++)
    {
        bak = bak << 2;
        cmd = bak / 256; //0xff;
        GBusSetBuffBit( cmd & 0x03, channel);
    }
    Bus[channel].Verify += (version & 1) ? 0x80 : 0;
//	bak =
    verify = (Bus[channel].Verify & 0x0f) + (Bus[channel].Verify >> 4);
    Bus[channel].Verify = verify & 0x07;
    Bus[channel].Verify += (version << 3);
    bak = Bus[channel].Verify << 2;
    for(i = 0; i < 3; i++)
    {
        bak = bak << 2;
        cmd = bak / 256; //0xff;
        GBusSetBuffBit( cmd & 0x03, channel);
    }
//	GBusSetBuffBit(bak,channel);
//    GBusSetBuffBit( (Bus[channel].Verify & 0x03),channel);
    return;
}

// ********************************************************************
// *  函数名：      GBusSetBusCommand
// *  创建日期：    2022年02月22日
// *  函数功能：    设置要发送的命令数据
// *  修改日期：    2022年02月22日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************

void GBusSetBusCommand(uint8 addr, uint8 dat[], uint8 cmd, uint8 channel)
{
    uint8 i, version;
    uint8 buff[20];
    uint8 address;
    union
    {
        uint8 byte[2];
        struct
        {
            uint16 ActBit: 1;  //0
            uint16 ActType: 2;
            uint16 Channel: 5; //
            uint16 Address: 8;
        } stru;
    } con;
    Bus[channel].Address = address;   //20170926
    Bus[channel].BuffCnt = 0;         //清
    Bus[channel].Verify = 0;
    Bus[channel].BroadcastCnt = 0;
    Bus[channel].NeedBroadcast = 0;
    Bus[channel].BroadcastTotal = 0;
    Bus[channel].ValidVerify = 0;
    Bus[channel].PulseWidth = 0;
    Bus[channel].BroadcastErr = 0;
    Bus[channel].BroadcastErr = 0;
    Bus[channel].ReceiveCount = 0;
    Bus[channel].ReceiveOk = 0;

//	version = System.Time.Stru.Month%8;  //20220222

    version = System.Protocol;       //20220709


    if((cmd == CMD_BUSM_CONTROL) || (cmd == CMD_BUSM_INTERVAL) || (cmd == CMD_BUSM_ADJUST))
    {
        i = dat[0] & 0x0f;
        dat[0] = i + ((~i) << 4);
    }
    switch(version)
    {
    case 0:
        for(i = 0; i < 10; i++)
        {
            buff[i] = ~(dat[i] + 109);
        }
        address = ~(addr + 109);
        break;
    case 1:
        for(i = 0; i < 10; i++)
        {
            buff[i] = ~(dat[i] + 119);
        }
        address = ~(addr + 119);
        break;
    case 2:
        for(i = 0; i < 10; i++)
        {
            buff[i] = ~(dat[i] + 129);
        }
        address = ~(addr + 129);
        break;
    case 3:
        for(i = 0; i < 10; i++)
        {
            buff[i] = ~(dat[i] + 139);
        }
        address = ~(addr + 139);
        break;
    case 4:
        for(i = 0; i < 10; i++)
        {
            buff[i] = (~dat[i]) - 149;
        }
        address = ~addr - 149;
        break;
    case 5:
        for(i = 0; i < 10; i++)
        {
            buff[i] = (~dat[i]) - 159;
        }
        address = ~addr - 159;
        break;
    case 6:
        for(i = 0; i < 10; i++)
        {
            buff[i] = (~dat[i]) - 169;
        }
        address = ~addr - 169;
        break;
    case 7:
        for(i = 0; i < 10; i++)
        {
            buff[i] = (~dat[i]) - 179;
        }
        address = ~addr - 179;
        break;
    default:
        for(i = 0; i < 10; i++)
        {
            buff[i] = ~(dat[i] + 109);
        }
        address = ~(addr + 109);
        break;
    }

    GBusSetBuffStart(channel);       //add start
    switch(cmd)
    {
    case CMD_BUSM_PATROL:
        GBusSetBuffByte(address, channel);
        break;
    case CMD_BUSM_RETURN_VALUE1:
        GBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE2:
        GBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE3:
        GBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 12;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE4:
        GBusSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 16;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_MEMORY:
        GBusSetBuffByte(address, channel);
        GBusSetBuffByte(buff[0], channel);
        Bus[channel].BroadcastTotal = 8 * (dat[0] >> 6);//20220318
        Bus[channel].NeedBroadcast = 1;
        break;
//        case CMD_BUSM_RETURN_VALUE_N:
//            MBusSetBuffByte(address,channel);
//            MBusSetBuffByte(buff[0],channel);
//            Bus[channel].BroadcastTotal = 8;
//            Bus[channel].NeedBroadcast = 1;
//            break;
    case CMD_BUSM_SET_VALUE:                     //need broadcast ?
    case CMD_BUSM_SET_LED:
        GBusSetBuffByte(address, channel);
        GBusSetBuffByte(buff[0], channel);
        for(i = 0; i < (dat[0] >> 6); i++) //20220318
        {
            GBusSetBuffByte(buff[1 + i], channel);
        }
        break;
    case CMD_BUSM_CONTROL:
        GBusSetBuffByte(address, channel);
//            i = buff[0]&0x0f;
//            GBusSetBuffByte(i + ((~i)<<4),channel);
//		    i = buff[0]&0x0f;
        GBusSetBuffByte(buff[0], channel);
        Bus[channel].ValidVerify = 1;
        Bus[channel].ValidBuff[0] = dat[0] & 0x0f; //buff[0]&0x0f;20220223
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_LINKAGE://20201217 add
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 2; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        Bus[channel].ValidVerify = 1;
        con.byte[0] = dat[0];//buff[0];
        con.byte[1] = dat[1];//buff[1];
        Bus[channel].ValidBuff[0] = (con.stru.ActBit << 3) + (con.stru.ActType << 1) + ((con.stru.ActType + con.stru.ActBit) & 1);
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_DISPLAY_SEND_ALARM:
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        if(System.Brand != BRAND_SC)
        {
            Bus[channel].BroadcastTotal = 8;//20211112
            Bus[channel].NeedBroadcast = 1;
        }
        break;
    case CMD_BUSM_DISPLAY_NOTE1:
    case CMD_BUSM_DISPLAY_NOTE2:
    case CMD_BUSM_DISPLAY_NOTE3:
    case CMD_BUSM_DISPLAY_NOTE4:
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 5; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_SEND_TIME:
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        break;
//		case CMD_BUSM_SEND_ALARM:
//			MBusSetBuffByte(address,channel);
//            for(i = 0;i < 4;i++)
//            {
//                MBusSetBuffByte(buff[i],channel);
//            }
//            Bus[channel].BroadcastTotal = 8;
//            Bus[channel].NeedBroadcast = 1;
//			break;
    case CMD_BUSM_SET_PROG:  //20201031
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 9; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        break;


    case CMD_BUSM_QUERY_HISTORY:   //20210405
        Bus[channel].BroadcastCnt = 0;
        Bus[channel].BroadcastTotal = 32;
        Bus[channel].NeedBroadcast = 1;
        GBusSetBuffByte(address, channel);
        for(i = 0; i < 2; i++)
        {
            GBusSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_QUERY_ALARM:
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_QUERY_ID1:
        Bus[channel].BroadcastCnt = 0;
        if(System.Brand == BRAND_SC)   //20210907
        {
            Bus[channel].BroadcastTotal = 24;
        }
        else
        {
            Bus[channel].BroadcastTotal = 32;
        }
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_QUERY_ID2:
        if(System.Brand == BRAND_SC)   //20210907
        {
            for(i = 0; i < 3; i++)
            {
                GBusSetBuffByte(buff[i], channel);
            }
        }
        else
        {
            for(i = 0; i < 4; i++)
            {
                GBusSetBuffByte(buff[i], channel);
            }
        }
        Bus[channel].BroadcastTotal = 24;
        Bus[channel].NeedBroadcast = 1;
        break;

    case CMD_BUSM_INFORM_LOGIN:

        break;
    case CMD_BUSM_RESET:
    case CMD_BUSM_MUTE:
        ;
    case CMD_BUSM_CLEAR_ALARM:
    case CMD_BUSM_LEARN://20230916
        GBusSetBuffByte(address, channel); //20231028 add
//		    GBusSetBuffByte(buff[0],channel);
        break;
    case CMD_BUSM_ADJUST:
    case CMD_BUSM_INTERVAL:
//            i = buff[0]&0x0f;
//            GBusSetBuffByte(i + ((~i)<<4),channel);
        GBusSetBuffByte(buff[0], channel);
        break;
    case CMD_BUSM_SET_ADDRESS:
        if(System.Brand == BRAND_SC)   //20210907
        {
            buff[5] = buff[6];  //20210913
            for(i = 0; i < 6; i++)
            {
                GBusSetBuffByte(buff[i], channel);
            }
        }
        else
        {
            for(i = 0; i < 7; i++)
            {
                GBusSetBuffByte(buff[i], channel);
            }
        }
        Bus[channel].ValidBuff[0] = dat[6];//buff[6];
        Bus[channel].ValidVerify = 1;
        Bus[channel].NeedBroadcast = 1;
        Bus[channel].BroadcastTotal = 8;
        break;
    default:
        GBusSetBuffByte(address, channel);
        cmd = CMD_BUSM_PATROL;
        break;
    }
    GBusSetBuffCmd(cmd, channel, version);
    Bus[channel].SendLength = Bus[channel].BuffCnt + 1;
}

//以上为GHED总线



void BusSetBusCommand(uint8 addr, uint8 dat[], uint8 cmd, uint8 channel)
{
    if(System.bNetMode == 0)
    {
        MBusSetBusCommand(addr, &dat[0], cmd, channel);
    }
    else if(System.bNetMode == 2)
    {
        GBusSetBusCommand(addr, &dat[0], cmd, channel);
    }
    else if(System.bNetMode == 3)  //20231027 add
    {
        GBusSetBusCommand(addr, &dat[0], cmd, channel);
    }
    else
    {
        MBusSetBusCommand(addr, &dat[0], cmd, channel);
    }
}

// ********************************************************************
// *  函数名：      CommunionData
// *  创建日期：    2014年11月21日
// *  函数功能：    交互数据
// *  修改日期：    2014年11月21日
// *  输入参数：    unit8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusCommunionData(uint8 channel)
{
//    uint16 count;
    uint16 plus;
    uint32 timerValue;
    uint8 recBuff[10];
    uint8 z;
    uint8 k;
//    uint16 j;
//    count = 0;
    Bus[channel].BroadcastCnt = 0;
    Bus[channel].BroadcastErr = 0;
    Bus[channel].ReceiveCount = 0;
    Bus[channel].ReceiveOk = 0;
    for(k = 0; k < 5; k++)
    {
        Bus[channel].ReceiveBuff[k] = 0;
    }
    while(1)
    {
        OpenTimer(channel);
        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);
        Bus[channel].ReceiveOk = 0;
        Bus[channel].BroadcastRecCnt = 0;
        Bus[channel].RecArrayCnt = 0;//20190221
        Bus[channel].Gate = 0;//20232111
        Bus[channel].RecPlus = 0;
        Bus[channel].RecPatrolOk = 0;//20210106
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventReceiveOk, 3))
        {
            if( channel == TEST_CHANNEL )
            {
//							LED_ON();
//                for(int m = 0; m < 1000; m++);
//							LED_OFF();
            }

            BusRecDeal(channel);
            MBusOutEnable(ON, channel, System.bNetMode); //20190228
            MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20190228
            if(Bus[channel].ReceiveOk == 0)
            {
                Bus[channel].BroadcastErr = 1;
                return ;
            }
            plus = Bus[channel].RecPlus;//20190227
            if(Bus[channel].BroadcastCnt == Bus[channel].BroadcastTotal)     //set new plus width
            {
                MBusMatchEnable(OFF, channel);
                MBusOutput(MBUS_HIGH, channel, System.bNetMode);
                MBusOutEnable(ON, channel, System.bNetMode);
                if(plus)   //20190125   有校验，必须要为0
                {
                    Bus[channel].BroadcastErr = 1;
                }
                return;
            }
            Bus[channel].ReceiveBuff[Bus[channel].BroadcastCnt++] = plus;
//			if(Bus[channel].BroadcastCnt == 6)//test
//			{
//				Bus[channel].SendOk = 0;
//			}
            if(Bus[channel].BroadcastCnt == Bus[channel].BroadcastTotal)
            {
                for(k = 0; k < 6; k++)
                {
                    recBuff[k] = 0;
                }
                z = 0x01;
                for(k = Bus[channel].BroadcastTotal; k; k--) //算长度
                {
                    recBuff[(Bus[channel].BroadcastTotal - 1) / 8 - (Bus[channel].BroadcastTotal - k) / 8] += z * Bus[channel].ReceiveBuff[k - 1];
                    z *= 2;
                    if( z == 0)
                    {
                        z = 0x1;
                    }
                }
                for(k = 0; k < 5; k++)
                {
                    Bus[channel].ReceiveBuff[k] = recBuff[k];
                }
                if(Bus[channel].ValidVerify)
                {
                    Bus[channel].ValidVerify = 0;
                    if(recBuff[0] != (Bus[channel].ValidBuff[0]))
                    {
                        Bus[channel].BroadcastErr = 1;
                        MBusMatchEnable(OFF, channel);
                        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
                        MBusOutEnable(ON, channel, System.bNetMode);
                        return ;
                    }
                }

            }
            OS_EnterRegion();//20230424

            CloseTimer(channel);
            SetTimerA(channel, 0);
            ClearTimerA(channel);

            Bus[channel].BeginReceive = 0;
//            OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running  20230415 change to
            timerValue = MBusReadTcValue(channel);//      //读计数值
//            timerValue += US_500;                          // 20150505  极限为输出100
            timerValue += US_500 + MBUS_BEGIN_CCAPL;                          // 20190604 拉长时间1.1MS，让没有登录上的重头开始
            MBusSetMatchValue(timerValue, channel); //设置匹配值
            Bus[channel].SendBuff[0] = timerValue + MBUS_INTERVAL_WIDTH;
            if(plus)
            {
                Bus[channel].SendBuff[1] = timerValue + MBUS_BROADCAST1_WIDTH;    //设置发送的数据
            }
            else
            {
                Bus[channel].SendBuff[1] = timerValue + MBUS_BROADCAST0_WIDTH;    //设置发送的数据
            }
            Bus[channel].SendBuff[2] = Bus[channel].SendBuff[1] + MBUS_INTERVAL_WIDTH;
            Bus[channel].SendBuff[3] = Bus[channel].SendBuff[2] + US_500 + 100;    //设置500US脉冲,极限320
            Bus[channel].SendBuff[4] = Bus[channel].SendBuff[3];      //设置500US脉冲,极限320
            Bus[channel].SendLength = 4;
            Bus[channel].SendCount = 0;
            Bus[channel].SendOk = 0;
//            OS_LeaveInterrupt();
            OS_LeaveRegion();//20230424
//            OS_LeaveNestableInterrupt();//20230415
            OS_EVENT_Reset(&Bus[channel].EventSendOk);
            Bus[channel].BroadcastRecCnt = 0;
            Bus[channel].RecArrayCnt = 0;//20190221
            Bus[channel].Gate = 0;//20232111
            MBusOutEnable(ON, channel, System.bNetMode);
            MBusOutput(MBUS_HIGH, channel, System.bNetMode);
//            MBusOutput(MBUS_TURN, channel, System.bNetMode);
            MBusMatchEnable(ON, channel); //设置成匹配状态
            SetTimerA(channel, 1);
            OpenTimer(channel);

            if(1 == OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 5))
//            if(Bus[channel].SendOk  == 0)
            {
                OS_EVENT_Reset(&Bus[channel].EventSendOk);
                Bus[channel].BroadcastErr = 1;
            }
            else
            {
                Bus[channel].ReceiveOk = 0;
            }
        }
        else
        {
            Bus[channel].BroadcastErr = 1;
        }
        if(Bus[channel].BroadcastErr)
        {
            return;
        }
    }

}

void MBusDowithReceiveData(uint8 channel)
{
    Bus[channel].PulseWidth = 0;
    Bus[channel].BroadcastErr = 0;
    if(Bus[channel].ReceiveOk)
    {
        Bus[channel].ReceiveOk = 0;
        Bus[channel].PulseWidth = Bus[channel].RecPlus;


    }
    else
    {

        Bus[channel].BroadcastErr = 1;
    }

}
int32 CalculateEndTime(void)
{
    int32 endtime = 0;
    if(System.BroadcastRoute)
    {
        endtime = (SYN_SEND_MS - 1) * 1000;
    }
    else
    {
        endtime =  (SYN_SEND_MS - 1 ) * 1000;

    }
    return endtime;

}

uint8  xxxx = 0;
uint8  test_cmd;
// ********************************************************************
// *  函数名：      BusCommunionCommand
// *  创建日期：    2014年11月20日
// *  函数功能：    总线交互,发送命令和接收数据
// *  修改日期：    2014年11月20日
// *  输入参数类型：unit8 uint8 uint8  地址 命令 通道
// *  输出参数类型：无
// *  返回信息：    无
// ********************************************************************
void MBusCommunionCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel)
{
    uint16 i;
    uint32 tcValue;

    ClearTimerA(channel);
    if(CheckBusShort(channel))//20211103
    {
        Bus[channel].BroadcastErr = 2;
        return;
    }

    if(cmd == CMD_BUSM_NULL)
    {
        MBusPrepareData(addr, channel);
    }
    else
    {
        BusSetBusCommand(addr, buff, cmd, channel); //指定命令20220630
    }
    if(channel == 2 )
        test_cmd = cmd;
    Bus[channel].SendCount = 0;
    Bus[channel].SendOk = 0;
    Bus[channel].BroadcastRecCnt = 0;
    Bus[channel].Gate = 0;//20232111
    Bus[channel].ReceiveCount = 0;
    Bus[channel].RecArrayCnt = 0;//20190221
    Bus[channel].RecPatrolOk = 0;//20201223
    Bus[channel].BeginReceive = 0;
    for(i = 0; i < MBUS_RECEIVE_LENGTH; i++)
    {
        Bus[channel].ReceiveBuff[i] = 0;
    }
    MBusOutEnable(ON, channel, System.bNetMode);
    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
    OS_Delay(1);//20230304
    OS_EnterRegion();//20230424
//    OS_EnterInterrupt(); // Inform embOS that interrupt code is running
//	OS_EnterNestableInterrupt();
    tcValue = 0;

    Bus[channel].SendBuff[0] += MBUS_BEGIN_CCAPL + tcValue;//20141125
    for(i = 1; i < Bus[channel].SendLength; i++)
    {
        Bus[channel].SendBuff[i] += Bus[channel].SendBuff[i - 1];
    }
    Bus[channel].SendBuff[i - 1] = Bus[channel].SendBuff[i - 2] + US_4000;   //stop bit
    Bus[channel].SendBuff[i] = Bus[channel].SendBuff[i - 1];

//同步处理，计算最终时间
    int32 adjust;
    adjust = CalculateEndTime();
    if(adjust < Bus[channel].SendBuff[i])
        adjust = 0;
    adjust = adjust - Bus[channel].SendBuff[i];
    adjust += channel * 3;
//		if(adjust <0)
//			 LED_ON();
//    adjust =	SY_TAB -15000/2 - Bus[channel].SendBuff[i];
    for(i = 0; i <= Bus[channel].SendLength; i++)
    {
        Bus[channel].SendBuff[i] += adjust;
    }

    MBusSetMatchValue(MBUS_BEGIN_CCAPL + tcValue + adjust, channel);
//    MBusSetMatchValue(MBUS_BEGIN_CCAPL + tcValue, channel);


    MBusOutput(MBUS_HIGH, channel, System.bNetMode);

    MBusMatchEnable(ON, channel);                     //

    //20241022增加，先清除，以后就不管
    Bus[channel].ReceiveOk = 0;
    Bus[channel].BroadcastRecCnt = 0;
    Bus[channel].RecArrayCnt = 0;//20190221
    Bus[channel].Gate = 0;//20232111
    Bus[channel].RecOver = 0;


    Bus[channel].SendReady = 1;

    ClearTimerA(channel);



    OS_LeaveRegion();
//    OS_LeaveNestableInterrupt();//20230415
    OS_EVENT_Reset(&Bus[channel].EventSendOk);
    if(Bus[channel].NeedBroadcast)
    {
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 500))
        {
            MBusCommunionData(channel);
        }
        else
        {
            i = 1;
        }
//        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);
        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
        MBusOutEnable(ON, channel, System.bNetMode);
        SetTimerA(channel, OFF);
        ClearTimerA(channel);

        return;
    }
    else
    {
        OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 120); //13ms
        OS_EVENT_Reset(&Bus[channel].EventSendOk);
        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);

        Bus[channel].ReceiveOk = 0;

        //低级中断设置标记，统一进行计算处理
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventReceiveOk, 2))
        {
//            if(channel == TEST_CHANNEL) {
//                LED_ON();
            BusRecDeal(channel);
            MBusDowithReceiveData(channel);
//                LED_OFF();
        }
//        }

//		BusInEnable(OFF,channel);

        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
        MBusOutEnable(ON, channel, System.bNetMode);
//			  if(channel ==0)
//				LED_OFF();
    }
    ClearTimerA(channel);

    SetTimerA(channel, OFF);

}


uint8 MBusQueryIdOne(uint8 channel)
{
    uint16 i;
    uint8 buff[10];
    MBusCommunionCommand(0, buff, CMD_BUSM_QUERY_ID1, channel);   //登录
    if(!Bus[channel].BroadcastErr)                                //如果成功
    {
        for(i = 0; i < 4; i++) //20210907
        {
            Bus[channel].SensorFrontID[i] = Bus[channel].ReceiveBuff[i];
        }
        return 1;
    }
    else
    {

        for(i = 0; i < 4; i++)
        {
            Bus[channel].SensorFrontID[i] = 0;
        }
        return 0;
    }
}

// ********************************************************************
// *  函数名：      QueryIdOne
// *  创建日期：    2017年08月28日
// *  函数功能：    查询前三个字节的ID
// *  修改日期：    2017年08月28日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    uint8
// ********************************************************************

uint8 MBusSetSensorAddress(uint8 addr, uint8 channel)
{
    OS_Delay(8);
    Bus[channel].ValidVerify = 1;
    Bus[channel].ValidBuff[0] = addr;
    MBusCommunionCommand(addr, Bus[channel].SensorID, CMD_BUSM_SET_ADDRESS, channel);
    if(!Bus[channel].BroadcastErr)                       //如果成功
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}

//一键启动或停止所有声光
uint8 MBusControlSoundLight(uint8 channel, uint8  dat)
{
    uint8  i;

    for(i = 0; i < ADDR_MAX; i++)
    {
        if(Bus[channel].ProgData[i].Stru.SensorType != TYPE_SOUND_LIGHT)
            continue;
        if(MBusControlModuleByAddress(channel, i + 1, dat) == OK)
        {
            NeatenAlarmInfo(channel, i + 1, 0, 0, ALARM_ACT, SensorAttribute[channel][i].SensorType, dat);
            continue;
        }
        if(MBusControlModuleByAddress(channel, i + 1, dat) == OK)
        {
            NeatenAlarmInfo(channel, i + 1, 0, 0, ALARM_ACT, SensorAttribute[channel][i].SensorType, dat);
            continue;
        }
        if(MBusControlModuleByAddress(channel, i + 1, dat) == OK)
        {
            NeatenAlarmInfo(channel, i + 1, 0, 0, ALARM_ACT, SensorAttribute[channel][i].SensorType, dat);
            continue;
        }

    }

    return OK;
}


uint8 IsModel3Module(uint8 channel, uint8 addr)
{

    if((Bus[channel].ProgData[addr].Stru.Trait & (1 << TRAIT_INPUT_MODE2 ))   && (Bus[channel].ProgData[addr].Stru.Trait & (1 << TRAIT_OUTPUT_MODE )))

//  	if((SensorAttribute[channel][addr].Trait & (1 << TRAIT_INPUT_MODE2)) && (SensorAttribute[channel][addr].Trait & (1 << TRAIT_OUTPUT_MODE) ))
        return 1;
    else return 0;

}



//启动或停止所有启动类型为3的模块，0电平，1脉冲，2低能耗，3复位后启动
uint8 MBusControlType3(uint8 channel, uint8  dat)
{
    uint8  i;

    for(i = 0; i < ADDR_MAX; i++)
    {
        if(  SensorAttribute[channel][i].SensorType != TYPE_OUTPUT
                && SensorAttribute[channel][i].SensorType != TYPE_INOUTPUT)
            continue;
        if(IsModel3Module(channel, i))
        {
            if(MBusControlModuleByAddress(channel, i + 1, dat) == OK )
                continue;
            //如果没有启动，再启动一次
            MBusControlModuleByAddress(channel, i + 1, dat);

        }
    }

    return OK;

}

uint8 MBusControlModuleByAddress(uint8 channel, uint8 addr, uint8 dat)
{
    uint8 buff[10];
    OS_Delay(8);
    if(channel >= LOOP_MAX)
    {
        return NOK;
    }
    Bus[channel].ValidVerify = 1;
    Bus[channel].ValidBuff[0] = dat & 0x0f;
    buff[0] = dat;
    if(dat)
        BrandCheckDisable(channel);
    MBusCommunionCommand(addr, buff, CMD_BUSM_CONTROL, channel);
    if(!Bus[channel].BroadcastErr)                       //如果成功
    {
        if(dat )
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.ControlByte = 1;
            SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct = 1;
        }
        else
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.ControlByte = 0;
            SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct = 0;
        }
        return OK;
    }
    else
    {
        return NOK;
    }
}

uint8 MBusControlUnit(uint8 channel, uint8 addr, uint8 dat[3]) //20201217 add linkage net
{

    union
    {
        uint8 byte[2];
        struct
        {
            uint16 ActBit: 1; //0
            uint16 ActType: 2;
            uint16 Channel: 5; //????
            uint16 Address: 8;
        } stru;
    } con;
    uint8 buff[10];
    OS_Delay(8);
    if(channel >= LOOP_MAX)
    {
        return NOK;
    }
    con.stru.Channel = dat[0];
    con.stru.Address = dat[1];
    con.stru.ActType = 1;
    con.stru.ActBit = dat[2] ? 1 : 0;
    buff[0] = con.byte[0];
    buff[1] = con.byte[1];
    MBusCommunionCommand(addr, buff, CMD_BUSM_LINKAGE, channel);
    if(!Bus[channel].BroadcastErr)                       //如果成功
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}
//20170828
uint8 MBusAddSensorRecord(uint16 count, uint8 channel)
{
    uint16 j;
    for(j = 0; j < count; j++)
    {
        if(SensorRecord[j].IdArray[0] == Bus[channel].SensorID[0]
                && SensorRecord[j].IdArray[1] == Bus[channel].SensorID[1]
                && SensorRecord[j].IdArray[2] == Bus[channel].SensorID[2]
                && SensorRecord[j].IdArray[3] == Bus[channel].SensorID[3]
                && SensorRecord[j].IdArray[4] == Bus[channel].SensorID[4]
                && SensorRecord[j].IdArray[5] == Bus[channel].SensorID[5]  //20210907
                && SensorRecord[j].Address == Bus[channel].SensorID[6])      //对比序列号
        {
            return 0;
        }
        else
        {
            continue;
        }
    }
    for(j = 0; j < MAX_NUM_LENGTH; j++)
    {
        SensorRecord[count].IdArray[j] = Bus[channel].SensorID[j];
    }
    SensorRecord[count].Address = Bus[channel].SensorID[6]; //5->6 20210907
    //20240812  增加，判断厂家是否匹配，如果不匹配，就报 品牌错误
    if(Bus[channel].NeedCheckBrand)
        CheckBrand(channel, count);
    return 1;


}

uint8 MBusQueryIdTwo(uint8 channel)
{
    uint8  ok = 0;
    uint8 i;
    uint16 j;
//    uint8 buff[8];

    for(j = 0; j < 10; j++) //10->20  20190404
    {
        if(0 == Bus[channel].Login)
        {
            return ok;
        }
        OS_Delay(10);
        MBusCommunionCommand(0, Bus[channel].SensorFrontID, CMD_BUSM_QUERY_ID2, channel);   //登录
        if(!Bus[channel].BroadcastErr)                       //如果成功
        {
            j = 0;
            for(i = 0; i < 4; i++)
            {
                Bus[channel].SensorID[i] = Bus[channel].SensorFrontID[i];
            }
            if(System.Brand == BRAND_SC)   //20211020
            {
                for(i = 0; i < 3; i++)
                {
                    Bus[channel].SensorID[i + 3] = Bus[channel].ReceiveBuff[i];
                }
                Bus[channel].SensorID[6] = Bus[channel].SensorID[5];
//				Bus[channel].SensorID[5] = 0;

            }
            else
            {
                for(i = 0; i < 3; i++)
                {
                    Bus[channel].SensorID[i + 4] = Bus[channel].ReceiveBuff[i];
                }
            }

            if(Bus[channel].RecordCount < ADDR_MAX)
            {
                if(MBusAddSensorRecord(Bus[channel].RecordCount, channel))
                {
                    Bus[channel].RecordCount++;
                    ok = 1;
                    j = 0; //20190404 add
                }
                else
                {
                    Bus[channel].ReceiveBuff[0] = 0;
                }
            }
            else
            {
                Bus[channel].ReceiveBuff[0] = 0;
            }
        }
        else
        {
            Bus[channel].ReceiveBuff[0] = 0;
        }
    }
    return ok;
}
void MBusRecordBusDevice(uint8 channel)
{
    uint16 cnt;
    uint8 buff[8];
    if(channel >= LOOP_MAX)
    {
        return;
    }

    Bus[channel].RecordCount = 0;
    for( cnt = 0; cnt < 8; cnt++ )
    {
        OS_Delay(10);
        MBusCommunionCommand(0, buff, CMD_BUSM_INFORM_LOGIN, channel);

    }

    cnt = 0;
    while( cnt < 5 )
    {
        if(0 == Bus[channel].Login)
        {
            break;
        }
        OS_Delay( 10 );
        if( MBusQueryIdOne(channel) )
        {
            cnt = 0;
            MBusQueryIdTwo(channel);
        }
        else
        {
            cnt++;
        }
    }
    OS_Delay(10);

}



uint8 MBusSetOneAddress(uint8 channel, uint8 addr)
{
    if(addr > ADDR_MAX || addr == 0)
    {
        return NOK;
    }
    if(MBusSetSensorAddress(addr, channel) || MBusSetSensorAddress(addr, channel) || MBusSetSensorAddress(addr, channel))
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}

void MBusClearSensorAlarm(uint8 channel)
{
    uint16 i;
    uint8 buff[8];
    for(i = 0; i < 3; i++)
    {
        MBusCommunionCommand(0, buff, CMD_BUSM_CLEAR_ALARM, channel);   //clear alarm broadcast command
        OS_Delay(10);
    }
		
}

void MBusResetAllSensor(uint8 channel, uint8 addr)
{
    uint8 i;
    uint8 buff[8];
    if(channel >= LOOP_MAX)
    {
        channel = LOOP_MAX - 1;
    }
    for(i = 0; i < 3; i++)
    {
        MBusCommunionCommand(addr, buff, CMD_BUSM_RESET, channel);   //clear alarm broadcast command
        OS_Delay(8);
    }
    Bus[channel].Cmd = CMD_BUS_PATROL;
		
}

void MBusCheckModuType(uint8 addr, uint8 channel)
{
    if(!Bus[channel].BroadcastErr)
    {
        if(SensorAttribute[channel][addr - 1].bProgram)
        {
            if(SensorAttribute[channel][addr - 1].SensorType == Bus[channel].ReceiveBuff[0])
            {
                SensorAttribute[channel][addr - 1].bSendTypeVerify = 0;
                if(SensorAttribute[channel][addr - 1].bTypeError)
                {
                    SensorAttribute[channel][addr - 1].bTypeError = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_TYPE_ERR, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                }
                SensorAttribute[channel][addr - 1].bSendTrait = 1;
            }
            else
            {
                //
                if(Bus[channel].ReceiveBuff[0])
                {
                    if(!SensorAttribute[channel][addr - 1].bTypeError)
                    {
                        SensorAttribute[channel][addr - 1].bTypeError = 1;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_TYPE_ERR, SensorAttribute[channel][addr - 1].SensorType, ADD);
                    }
                }
            }
        }
        else
        {
            if(SensorAttribute[channel][addr - 1].Isolate == TRAIT_BAK) //20230715
            {
                //此处初始化了探测器的类型，有可能造成未编后，复位报故障的问题，在MBusInitProg中专门清除这个数据
                SensorAttribute[channel][addr - 1].SensorType = Bus[channel].ReceiveBuff[0]; //20230715
                SensorAttribute[channel][addr - 1].bSendTrait = 1; //20230715
                SensorAttribute[channel][addr - 1].bSendTypeVerify = 0;
            }
        }
    }
    return;
}




void MBusPrepareData(uint8 addr, uint8 channel)
{
    uint8 buff[10];
//    uint8 i;

    if(addr == 0)
    {
        BusSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);    //巡检
        return ;
    }
    else
    {
//        if(Bus[channel].NeedFastAlarm == 0)
//        {
        if(SensorAttribute[channel][addr - 1].bSendTypeVerify)                   //检类型
        {
            Bus[channel].State = MBUS_SEND_TYPE_CHECK;
        }
        else if(SensorAttribute[channel][addr - 1].bSendTrait)
        {
            Bus[channel].State = MBUS_SEND_TRAIT;
        }
        else if(SensorAttribute[channel][addr - 1].bSendAskVersion)
        {
            Bus[channel].State = MBUS_SEND_ASK_VERSION;
        }
//            else if(SensorAttribute[channel][addr-1].bSendControlByte)    //check err
//            {
//                Bus[channel].State = MBUS_SEND_CONTROL;
//            }
        else
        {
            switch(SensorAttribute[channel][addr - 1].SensorType)
            {
            case TYPE_NO:     //没有探测器
                Bus[channel].State = MBUS_SEND_TYPE_CHECK;
                break;
            case TYPE_SMOKE:
                if(SensorAttribute[channel][addr - 1].bSendGate8) //send gate value
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
                }
                else if(SensorAttribute[channel][addr - 1].bSendAskValueAve) //20240125 change
                {
                    Bus[channel].State  = MBUS_SEND_ASK_AVE;
                }
                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;//20230126
            case TYPE_TEMP:
            case  TYPE_CLOSE:
            case  TYPE_BI_CLOSE:
            case  TYPE_INTERFACE:
            case TYPE_BUS_GATEWAY://20190529
            case TYPE_PRESS_GATEWAY:
            case TYPE_EPS:
            case TYPE_CO_GATEWAY://20230527
                if(SensorAttribute[channel][addr - 1].bSendGate8)
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
                }
                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            case TYPE_METHANE:
            case TYPE_CO:

                if(SensorAttribute[channel][addr - 1].bSendGate8)
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
                }
                else if(SensorAttribute[channel][addr - 1].bSendTime)
                {
                    Bus[channel].State = MBUS_SEND_TIME;
                }
                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            case  TYPE_ONE_VA:
            case  TYPE_TRI_VA:
            case  TYPE_TRI_VOLTAGE:
            case  TYPE_TRI_V:
            case  TYPE_ONE_VOLTAGE:
            case  TYPE_ONE_V:
            case  TYPE_TRI_CURRENT:
                if(SensorAttribute[channel][addr - 1].bSendGate16)
                {
                    Bus[channel].State = MBUS_SEND_GATE16;
                    Bus[channel].Gate16 = SensorAttribute[channel][addr - 1].Sensor.Power.Gate16;
                }
                else if(SensorAttribute[channel][addr - 1].bSendGate16L)
                {
                    Bus[channel].State = MBUS_SEND_GATE16L;
                    Bus[channel].Gate16 = SensorAttribute[channel][addr - 1].Sensor.Power.Gate16L;
                }

                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            case  TYPE_HAND:
            case  TYPE_HYDRANT:
            case  TYPE_INPUT:
//                    case  TYPE_INTERFACE:
            case  TYPE_OUTPUT:
            case  TYPE_INOUTPUT:
            case  TYPE_DIRECT_MODULE:

            case  TYPE_OPEN:
            case  TYPE_BI_OPEN:
            case  TYPE_SHUT:
            case  TYPE_SOUND_LIGHT:
            case  TYPE_AUTO:
            case  TYPE_LAMP:
            case  TYPE_AUTO_INDICATOR:
            case  TYPE_ACT_STOP:
            case  TYPE_SPEAKER:
            case  TYPE_PRESSURE:

            case TYPE_BUS_DIRVE:  //20181211
            case TYPE_BUS_POWER:
                Bus[channel].State  = MBUS_SEND_PATROL;
                break;

            case  TYPE_CREEPAGE_4 :
            case  TYPE_CREEPAGE:
            case  TYPE_COMPLEX:
                if(SensorAttribute[channel][addr - 1].bSendGate16)
                {
                    Bus[channel].State = MBUS_SEND_GATE16;
                    Bus[channel].Gate16 = SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16;


                }
                else if(SensorAttribute[channel][addr - 1].bSendGate8)
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
                }
//                        else if(SensorAttribute[channel][addr-1].bSendAskValue1)
//                        {
//                            Bus[channel].State  = MBUS_SEND_ASK_VALUE21;
//                        }
                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            case  TYPE_DISPLAY:
                if(SensorAttribute[channel][addr - 1].Sensor.Display.bSendAlarm)
                {

                    Bus[channel].State = MBUS_SEND_ALARM;

                }

                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            default:
                Bus[channel].State  = MBUS_SEND_PATROL;
                break;
            }

        }
        switch(Bus[channel].State)
        {
        case MBUS_SEND_TYPE_CHECK:
            buff[0] = (1 << 6) | RET_DEVICE_TYPE;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_ASK_VERSION:
            buff[0] = (1 << 6) | RET_VERSION;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_TRAIT:
            buff[0] = (1 << 6) | SET_VALUE_TRAIT;
            buff[1] = SensorAttribute[channel][addr - 1].Trait;
            BusSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;
        case MBUS_SEND_GATE8:   //8bit
            buff[0] = (1 << 6) | SET_VALUE_GATE8;
            buff[1] = SensorAttribute[channel][addr - 1].Gate8;
            BusSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;
        case MBUS_SEND_GATE16:   //16bit
            buff[0] = (2 << 6) | SET_VALUE_GATE16;
            buff[1] = Bus[channel].Gate16 % 256;
            buff[2] = Bus[channel].Gate16 / 256;
            BusSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;

        case MBUS_SEND_GATE16L:   //16bit
            buff[0] = (2 << 6) | SET_VALUE_GATE16L;
            buff[1] = Bus[channel].Gate16 % 256;
            buff[2] = Bus[channel].Gate16 / 256;
            BusSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;
        case MBUS_SEND_ASK_AVE:   //8bit
            buff[0] = (1 << 6) | RET_AVE;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_ASK_VALUE1:   //8bit
            buff[0] = (1 << 6) | RET_VALUE1;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_ASK_VALUE2:   //8bit
            buff[0] = (1 << 6) | RET_VALUE2;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_ASK_VALUE21:   //16bit
            buff[0] = (2 << 6) | RET_VALUE1;
            BusSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_PATROL:
            BusSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);
            break;
        case MBUS_SEND_TIME:
            buff[0] = System.Time.Buff[0];
            buff[1] = System.Time.Buff[1];
            buff[2] = System.Time.Buff[2];
            buff[3] = System.Time.Buff[3];
            BusSetBusCommand(addr, buff, CMD_BUSM_SEND_TIME, channel);
            break;
        case MBUS_SEND_ALARM:
            if(Bus[channel].Display.SendBuff[1] == TYPE_SMOKE)
            {
                buff[0] = 0x11;
            }
            else if(Bus[channel].Display.SendBuff[1] == TYPE_TEMP)
            {
                buff[0] = 0x12;
            }
            else if(Bus[channel].Display.SendBuff[1] == TYPE_HAND)
            {
                buff[0] = 0x13;
            }
            else if(Bus[channel].Display.SendBuff[1] == TYPE_INTERFACE)
            {
                buff[0] = 0x14;
            }
            else if(Bus[channel].Display.SendBuff[1] == TYPE_INPUT)
            {
                buff[0] = 0x15;
            }
            else
            {
                buff[0] = 0x14;
            }
            Bus[channel].FastBuff[1] = Bus[channel].Display.SendBuff[4];
            Bus[channel].FastBuff[2] = Bus[channel].Display.SendBuff[5];
            BusSetBusCommand(addr, buff, CMD_BUSM_DISPLAY_SEND_ALARM, channel);
            break;

        default:
            BusSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);
            break;
        }
    }
}



uint8 SecondOver(uint8 oldSecond, uint8 secondLen)
{
    uint8 i;
    i = Timer.SecondCount - oldSecond;
    if(i >= secondLen)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void MBusCheckComFault(uint8 addr, uint8 channel)
{
//    uint8 i;  //20201218

    if(2 == Bus[channel].BroadcastErr)
    {
        return;
    }
    if(Bus[channel].BroadcastErr)                              //没有返回
    {
        if(Bus[channel].RecPatrolOk)
        {
//            Bus[channel].RecPatrolOk = 0;//20201223
            return ;
        }
        if(SensorAttribute[channel][addr - 1].ComFaultTime == NORMAL_STATUS)          //0xaa
        {
            SensorAttribute[channel][addr - 1].ComFaultTime = Timer.SecondCount;      //init
        }
        if( SecondOver(SensorAttribute[channel][addr - 1].ComFaultTime, System.OverSecond) > 0 ) //故障时间是否溢出
        {
//            if(!SensorAttribute[channel][addr-1].bFire && !SensorAttribute[channel][addr-1].Sensor.Module.bInputLineFault )   //没有火警和断线
//            {    //20181022 remove
            if(SensorAttribute[channel][addr - 1].bFault)          //已经报过故障，不再报
            {
                return ;
            }
            else
            {
                if((SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VOLTAGE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VOLTAGE))
                {
                    SensorAttribute[channel][addr - 1].Status = 0x77;
                }
                else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_CURRENT)
                {
                    SensorAttribute[channel][addr - 1].Status = 0x08;
                }
                else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VA) || SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VA)
                {
                    SensorAttribute[channel][addr - 1].Status = 0x87;
                }

                SensorAttribute[channel][addr - 1].bFault = 1;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FAULT, SensorAttribute[channel][addr - 1].SensorType, ADD);

            }
        }
    }
    else                                           //有返回，要判断是什么错误
    {
        SensorAttribute[channel][addr - 1].ComFaultTime = NORMAL_STATUS;  //0xaa
        if(SensorAttribute[channel][addr - 1].bFault )
        {
            if((SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VOLTAGE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VOLTAGE))
            {
                SensorAttribute[channel][addr - 1].Status = 0;
            }
            else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_CURRENT)
            {
                SensorAttribute[channel][addr - 1].Status = 0;
            }
            else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VA) || SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VA)
            {
                SensorAttribute[channel][addr - 1].Status = 0;
            }
            SensorAttribute[channel][addr - 1].bFault = 0;
            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FAULT, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
        }

    }
    return ;
}

int  test_cnt;

//处理烟感和温感的报警信息
void MBusManageSmokeInfo(uint8 channel, uint8 addr)
{
    uint8 alarmMode, i;
    uint32 status;
    uint8 find = 0;
    uint8 buff[10];
//    uint8 gate;
//    uint16 value;
//    Bus[channel].NeedFastAlarm = 0;
    status = Bus[channel].ReceiveBuff[0];

    if(status & 0x01)//火警
    {
        OS_Delay(8);
        OS_Delay(3);
        //20241227修改  增加火警判断次数到4次，连续发送

        for( test_cnt = 0; test_cnt < 3; test_cnt++)
        {
            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
            if(!Bus[channel].BroadcastErr)
            {
                OS_Delay(8);
                status = Bus[channel].ReceiveBuff[0];
                if(!(status & 0x01) )
                    break;

            }
            else
            {
                return;
            }
        }
        if(test_cnt != 3)
        {
            //火警确认没有达到4次
            return;
        }


        //读取检测值
        if(SensorAttribute[channel][addr - 1].SensorType == TYPE_SMOKE)
        {
            buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
        }
        else
        {
            buff[0] = RET_TEMP1 + 0x40;   //返回二个字节
        }
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel); //2018add
        if(Bus[channel].BroadcastErr == 0)
        {
//            value = Bus[channel].ReceiveBuff[0];
            if(SensorAttribute[channel][addr - 1].SensorType == TYPE_SMOKE)
            {
                SensorAttribute[channel][addr - 1].Sensor.Smoke.Value1 = Bus[channel].ReceiveBuff[0];	//20231208
                SensorAttribute[channel][addr - 1].Sensor.Smoke.Value2 = Bus[channel].ReceiveBuff[1];
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Temp.ValueOut = Bus[channel].ReceiveBuff[0];
            }

            alarmMode = SensorAttribute[channel][addr - 1].Trait >> 6;
            if(alarmMode > 2) //如果没有设置，默认为0
            {
                alarmMode = 0;
            }
            find = 0;
            if(alarmMode == 0)  // 普通
            {
                SensorAttribute[channel][addr - 1].bFire = 1;
                SensorAttribute[channel][addr - 1].bPreFire = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);      //2015
            }
            else if(alarmMode == 1) //同一区域，两个或以上
            {
                for(i = 0; i < System.PreFireTail; i++)
                {
                    if(System.PreFireBuff[i].Stru.FireZone ==  GetFireZone(channel, addr - 1))
                    {
                        if((System.PreFireBuff[i].Stru.Channel != channel) || (System.PreFireBuff[i].Stru.Address != addr))
                        {
                            SensorAttribute[channel][addr - 1].bFire = 1;
                            SensorAttribute[channel][addr - 1].bPreFire = 0;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_PRE_FIRE, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                            find = 1;
                            break;
                        }
                    }
                }
                if(0 == find)
                {
                    for(i = 0; i < System.ShareLinkTail; i++)      //同分区
                    {
                        if(System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE)
                        {
//                            if(SensorAttribute[channel][addr - 1].FireZone == System.ShareLinkBuff[i].Stru.FireZone)
                            if(GetFireZone(channel, addr - 1) == System.ShareLinkBuff[i].Stru.FireZone)
                            {
                                if((channel != System.ShareLinkBuff[i].Stru.Channel) || (addr != System.ShareLinkBuff[i].Stru.Address))
                                {
                                    SensorAttribute[channel][addr - 1].bFire = 1;
                                    SensorAttribute[channel][addr - 1].bPreFire = 0;
                                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);
                                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_PRE_FIRE, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                                    find = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
                if(0 == find)
                {
                    SensorAttribute[channel][addr - 1].bPreFire = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_PRE_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);
                }
            }
            else //不同部位两探测器报警
            {
                if(System.bFire || System.PreFireTotal)
                {
                    SensorAttribute[channel][addr - 1].bFire = 1;
                    SensorAttribute[channel][addr - 1].bPreFire = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_PRE_FIRE, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                }
                else
                {
                    SensorAttribute[channel][addr - 1].bPreFire = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_PRE_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);
                }
            }
//            }
        }
        else
        {
            return ;
        }

    }
    else if(status & 0x04)     //4->c                          // else new model the sensor
    {

        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.bSensorErr == 0) //sensor err
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Smoke.InLineFaultTime == NORMAL_STATUS) //record the begin time
            {
                SensorAttribute[channel][addr - 1].Sensor.Smoke.InLineFaultTime = Timer.SecondCount;
            }
            else
            {
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Smoke.InLineFaultTime, 40) > 0)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Smoke.bSensorErr = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, SensorAttribute[channel][addr - 1].SensorType, ADD); // 20190603
                }
            }
        }
    }
    else
    {
        SensorAttribute[channel][addr - 1].Sensor.Smoke.InLineFaultTime = NORMAL_STATUS;
        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.bSensorErr) //sensor err
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.bSensorErr = 0;
            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
        }
    }

    if(status & 0x08)                               // else new model the sensor
    {

        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.bOld == 0) //sensor err
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Smoke.InLine2FaultTime == NORMAL_STATUS) //record the begin time
            {
                SensorAttribute[channel][addr - 1].Sensor.Smoke.InLine2FaultTime = Timer.SecondCount;
            }
            else
            {
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Smoke.InLine2FaultTime, 40) > 0)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Smoke.bOld = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OLD, SensorAttribute[channel][addr - 1].SensorType, ADD); // 20190603
                }
            }
        }
    }
    else
    {
        SensorAttribute[channel][addr - 1].Sensor.Smoke.InLine2FaultTime = NORMAL_STATUS;
        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.bOld) //sensor err
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.bOld = 0;
            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OLD, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
        }
    }
}

//处理回路巡检后的数据
void MBusManageSensorInfo(uint8 addr, uint8 channel)
{
    uint8 type;
    uint8 buff[8];
    uint8 i;
    uint32 currentGate, diff;
    union
    {
        struct
        {
            uint16 AlarmType: 5;
            uint16 SensorType: 5;
            uint16 SubAddr: 6;
        } Str;
        uint16 Status;
    } gateway;

    union
    {
        struct
        {
            uint16 AlarmType: 5;
            uint16 SensorType: 3;
            uint16 Addr: 8;
        } Str;
        uint16 Status;
    } eps;


    uint8 alarmType;
    uint8 sensorType;
    uint8 status = 0;
    if(SensorAttribute[channel][addr - 1].bTypeError)
    {
        return;
    }
    type = SensorAttribute[channel][addr - 1].SensorType;
    switch(type)
    {
    case TYPE_SMOKE:
        //窄脉冲，表示没有报警，不处理，宽脉冲进一步读取报警信息以及检测值等
        if(0 == Bus[channel].PulseWidth)
        {

//				OS_Delay(5);
//				buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
//				MBusCommunionCommand(addr,buff,CMD_BUSM_RETURN_MEMORY,channel);//20230125 add
//				if(Bus[channel].BroadcastErr == 0)//20230125 解决有个别烟感不能正常报警的情况
//				{
//					SensorAttribute[channel][addr - 1].Sensor.Smoke.Value1 = Bus[channel].ReceiveBuff[0];
//					if(Bus[channel].ReceiveBuff[0] > 168)
//					{
//						SensorAttribute[channel][addr - 1].Sensor.Smoke.Cnt ++;
//					}
//					else
//					{
//						SensorAttribute[channel][addr - 1].Sensor.Smoke.Cnt = 0;
//					}
//					if(SensorAttribute[channel][addr - 1].Sensor.Smoke.Cnt >= 3)
//					{
//						NeatenAlarmInfo(channel,addr,0,0,ALARM_FIRE,SensorAttribute[channel][addr-1].SensorType,ADD);
//					}
//				}
            return ;
        }
        //在没有火警时，需要进行数据处理，如果已经确认，就不再处理数据，判断条件时火警和预警
        if((SensorAttribute[channel][addr - 1].bFire == 0) && (SensorAttribute[channel][addr - 1].bPreFire == 0))
        {

            OS_Delay(8);
            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
            if(!Bus[channel].BroadcastErr)
            {
                MBusManageSmokeInfo(channel, addr);
            }
            else
            {

            }
        }
        break;
    case TYPE_TEMP:
        if(0 == Bus[channel].PulseWidth)
        {
            return ;
        }
        if((SensorAttribute[channel][addr - 1].bFire == 0) && (SensorAttribute[channel][addr - 1].bPreFire == 0))
        {
            OS_Delay(8);
            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
            if(!Bus[channel].BroadcastErr)
            {
                MBusManageSmokeInfo(channel, addr);
            }
            else
            {

            }
        }
        break;
    case TYPE_METHANE:
    case TYPE_CO:
        if(0 == Bus[channel].PulseWidth)
        {
            OS_Delay(8);
            buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            if(Bus[channel].BroadcastErr == 0)
            {
                SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            }
            return ;
        }
        if((SensorAttribute[channel][addr - 1].bFire == 0) && (SensorAttribute[channel][addr - 1].bPreFire == 0))
        {
            OS_Delay(8);
            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
            if(!Bus[channel].BroadcastErr)
            {
                if(Bus[channel].ReceiveBuff[0] & 0x01)
                {
                    if(SensorAttribute[channel][addr - 1].bDelay)
                    {
                        if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Methane.DelaySecond, SensorAttribute[channel][addr - 1].Sensor.Methane.Delay))
                        {

                            OS_Delay(10);
                            buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
                            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                            if(Bus[channel].BroadcastErr == 0)
                            {
                                SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                                if(SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 >= /*50)*/SensorAttribute[channel][addr - 1].Sensor.Methane.Gate16)
                                {
                                    SensorAttribute[channel][addr - 1].bDelay = 0;
                                    SensorAttribute[channel][addr - 1].bFire = 1;
                                    SensorAttribute[channel][addr - 1].bPreFire = 0;
                                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_DELAY, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);      //2015
                                }
                            }

                        }
                    }
                    else
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Methane.Delay)
                        {

                            SensorAttribute[channel][addr - 1].bDelay = 1;
                            SensorAttribute[channel][addr - 1].Sensor.Methane.DelaySecond = Timer.SecondCount;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_DELAY, SensorAttribute[channel][addr - 1].SensorType, ADD);
                        }
                        else
                        {
                            OS_Delay(10);
                            buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
                            MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                            if(Bus[channel].BroadcastErr == 0)
                            {
                                SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                                if(SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 >= /*50)*/SensorAttribute[channel][addr - 1].Sensor.Methane.Gate16)
                                {
                                    SensorAttribute[channel][addr - 1].bFire = 1;
                                    SensorAttribute[channel][addr - 1].bPreFire = 0;
                                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, SensorAttribute[channel][addr - 1].SensorType, ADD);      //2015
                                }
                            }
                        }
                    }
                }
                else if(Bus[channel].ReceiveBuff[0] & 0x04)                               // 增加了传感故障20220926
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Methane.bSensorErr == 0) //sensor err
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Methane.InLineFaultTime == NORMAL_STATUS) //record the begin time
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Methane.InLineFaultTime = Timer.SecondCount;
                        }
                        else
                        {
                            if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Methane.InLineFaultTime, 40) > 0)
                            {
                                SensorAttribute[channel][addr - 1].Sensor.Methane.bSensorErr = 1;
                                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, SensorAttribute[channel][addr - 1].SensorType, ADD); // 20190603
                            }
                        }
                    }
                }
                else
                {
                    SensorAttribute[channel][addr - 1].Sensor.Methane.InLineFaultTime = NORMAL_STATUS;
                    if(SensorAttribute[channel][addr - 1].Sensor.Methane.bSensorErr) //sensor err
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Methane.bSensorErr = 0;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, SensorAttribute[channel][addr - 1].SensorType, REDUCE);
                    }
                }
            }
            else
            {

            }
        }
        break;
    case  TYPE_HAND:
        if(0 == Bus[channel].PulseWidth)  //20230201
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(0 == SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
            {
                if(Bus[channel].ReceiveBuff[0] & 0x01)  //act
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct == 0)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, TYPE_HAND, ADD);
                        SensorAttribute[channel][addr - 1].bFire = 1;
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    }
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04) //传感故障   //20230110 add
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 30) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x08) && (SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 30) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_TEL_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_TEL_LINE_FAULT, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                    }
                }
            }
        }

        break;
    case  TYPE_HYDRANT:
        if(0 == Bus[channel].PulseWidth)  //20230201
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 0x01)  //act
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, TYPE_HYDRANT, ADD);
                }
            }
            else           // 动作消失
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, TYPE_HYDRANT, REDUCE);
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04) //传感故障   //20230110 add
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 30) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
        }
        break;
    case  TYPE_OUTPUT:

        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
        {
            if(!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
            {
                if(Bus[channel].PulseWidth)
                {
                    OS_Delay(8);
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
                    if(!Bus[channel].BroadcastErr)
                    {
                        if(Bus[channel].ReceiveBuff[0] & 0x08) //输出线状态
                        {
                            if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                            {
                                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                            }
                            if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                            {
                                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, TYPE_OUTPUT, ADD);
                                SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                            }
                        }
                    }
                }
            }
            else
            {
                if(Bus[channel].PulseWidth == 0)
                {
                    OS_Delay(8);
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
                    if(!Bus[channel].BroadcastErr)
                    {
                        if(Bus[channel].ReceiveBuff[0] == 0) //输出线状态
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, TYPE_OUTPUT, REDUCE);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                        }
                    }
                }
            }
        }
        break;
    case TYPE_INOUTPUT:
    case TYPE_DIRECT_MODULE:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 0x01)  //act
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x08) && (SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                    }
                }
            }
        }
        break;
    case TYPE_SOUND_LIGHT:
    case TYPE_LAMP:
    case TYPE_AUTO_INDICATOR:
        break;

    case TYPE_CO_GATEWAY:  //20240307添加，解决网关输入断线报交流故障的问题
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE4, channel);
        if(!Bus[channel].BroadcastErr)
        {
            gateway.Status = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            if(gateway.Status)
            {
                //判断是否是网关还是直接接部件
                if(gateway.Str.SubAddr == 0)//20190110 add
                {
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 2)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 3)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 4)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 5)
                    {
                        alarmType = ALARM_ACT;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 6)
                    {
                        alarmType = ALARM_FEEDBACK;
                        sensorType = TYPE_CO_GATEWAY;
                    }
                    else if(alarmType == 7)
                    {
                        alarmType = ALARM_SHORT;
                        sensorType = TYPE_BUS;
                    }
                    else
                    {
                        alarmType = 0;
                        sensorType = 0;
                        return ;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
                else
                {
                    sensorType = TYPE_CO;
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_FIRE;
                        sensorType = TYPE_CO;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
            }
        }
        break;
    case TYPE_BUS_GATEWAY:
//    case TYPE_CO_GATEWAY://20230527
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE4, channel);
        if(!Bus[channel].BroadcastErr)
        {
            gateway.Status = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            if(gateway.Status)
            {
                if(gateway.Str.SubAddr == 0)//20190110 add
                {
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_AC_FAULT;
                        sensorType = TYPE_CONTROLLER;
                    }
                    else if(alarmType == 2)
                    {
                        alarmType = ALARM_BATTERY_FAULT;
                        sensorType = TYPE_CONTROLLER;
                    }
                    else if(alarmType == 3)
                    {
                        alarmType = ALARM_COM_FAULT;
                        sensorType = TYPE_NET;
                    }
                    else if(alarmType == 4)
                    {
                        alarmType = ALARM_SHORT;//ALARM_BUS_FAULT;
                        sensorType = TYPE_BUS;
                    }
                    else if(alarmType == 5)//20221017
                    {
                        if(type == TYPE_CO_GATEWAY)
                        {
                            alarmType = ALARM_FIRE;//ALARM_BUS_FAULT;
                            sensorType = TYPE_CONTROLLER;
                        }
                        else
                        {
                            alarmType = ALARM_ACT;
                            sensorType = type;
                        }
                    }
                    else if(alarmType == 6)
                    {
                        alarmType = ALARM_FEEDBACK;
                        sensorType = type;
                    }
                    else
                    {
                        alarmType = 0;
                        sensorType = 0;
                        return ;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
                else
                {
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        gateway.Str.AlarmType &= 0x0f;
                        i = 0;
                        if(gateway.Str.SensorType == 19)//20230424
                        {
                            i = 32;
                        }
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, gateway.Str.AlarmType, gateway.Str.SensorType + i, REDUCE);
                    }
                    else
                    {

                        i = 0;
                        if(gateway.Str.SensorType == 19)//20230424
                        {
                            i = 32;
                        }
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, gateway.Str.AlarmType, gateway.Str.SensorType + i, ADD);
                    }
                }
            }
        }
        break;

    case TYPE_PRESS_GATEWAY:  //20191118 add
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE4, channel);
        if(!Bus[channel].BroadcastErr)
        {
            gateway.Status = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            if(gateway.Status)
            {
                if(gateway.Str.SubAddr == 0)//20190110 add
                {
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 2)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 3)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 4)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 5)
                    {
                        alarmType = ALARM_ACT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 6)
                    {
                        alarmType = ALARM_FEEDBACK;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 7)
                    {
                        alarmType = ALARM_SHORT;
                        sensorType = TYPE_BUS;
                    }
                    else
                    {
                        alarmType = 0;
                        sensorType = 0;
                        return ;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
                else
                {
                    sensorType = TYPE_PRESSURE;
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_AIR_PRESSURE;
                        sensorType = TYPE_PRESSURE;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
            }
        }
        break;


    case TYPE_EPS://20201103
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE4, channel);
        if(!Bus[channel].BroadcastErr)
        {
//                Bus[channel].TestCount++;
            eps.Status = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            if(eps.Status)//20201218 changed
            {
                sensorType = EpsSensorMapBuff[eps.Str.SensorType & 0x07].Type;
                alarmType = EpsAlarmMapBuff[eps.Str.AlarmType & 0x0f].Type;
                if(eps.Str.AlarmType & 0x10) //reduce 20201218 add
                {
                    if(sensorType == TYPE_EPS)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, alarmType, sensorType, REDUCE);
//                            if(alarmType == ALARM_FAULT)
//                            {
//                                for(i = 0;i < 128;i++)//20201221
//                                {
//                                    if(System.GatewayProData[addr - 3][i] & 0x07)
//                                    {
//                                        NeatenAlarmInfo(addr - 1,i + 1,0,ALARM_FAULT,EpsSensorMapBuff[System.GatewayProData[addr - 3][i]&0x07].Type,0);
//                                    }
//                                }
//                            }
                    }
                    else
                    {
                        NeatenAlarmInfo(addr - 1, eps.Str.Addr, 0, 0, alarmType, sensorType, REDUCE);
                    }
                }
                else
                {
                    if(sensorType == TYPE_EPS)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, alarmType, sensorType, ADD);
//                            if(alarmType == ALARM_FAULT)//20201221
//                            {
//                                for(i = 0;i < 128;i++)
//                                {
//                                    if(System.GatewayProData[addr - 3][i] & 0x07)
//                                    {
//                                        NeatenAlarmInfo(addr - 1,i + 1,0,ALARM_FAULT,EpsSensorMapBuff[System.GatewayProData[addr - 3][i]&0x07].Type,ADD);
//                                    }
//                                }
//                            }
                    }
                    else
                    {
                        NeatenAlarmInfo(addr - 1, eps.Str.Addr, 0, 0, alarmType, sensorType, ADD);
                    }
                }
            }
        }
        else
        {
//                Bus[channel].TestCount2++;
        }
        break;

    case TYPE_CONTROLLER:

        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        OS_Delay(3);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE4, channel);
        if(!Bus[channel].BroadcastErr)
        {
            gateway.Status = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
            if(gateway.Status)
            {
                if(gateway.Str.SubAddr == 0)//20190110 add
                {
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 2)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 3)
                    {
                        alarmType = ALARM_INPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 4)
                    {
                        alarmType = ALARM_OUTPUT_LINE_FAULT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 5)
                    {
                        alarmType = ALARM_ACT;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 6)
                    {
                        alarmType = ALARM_FEEDBACK;
                        sensorType = TYPE_PRESS_GATEWAY;
                    }
                    else if(alarmType == 7)
                    {
                        alarmType = ALARM_SHORT;
                        sensorType = TYPE_BUS;
                    }
                    else
                    {
                        alarmType = 0;
                        sensorType = 0;
                        return ;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
                else
                {
                    sensorType = TYPE_PRESSURE;
                    alarmType = gateway.Str.AlarmType & 0x0f;
                    if(alarmType == 1)
                    {
                        alarmType = ALARM_AIR_PRESSURE;
                        sensorType = TYPE_PRESSURE;
                    }
                    if(gateway.Str.AlarmType & 0x10)
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, REDUCE);
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, gateway.Str.SubAddr, 0, alarmType, sensorType, ADD);
                    }
                }
            }
        }
        break;
    case  TYPE_INPUT:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 1) //1动作
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct == 0)   //
                {
                    if(( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType >= 1) &&  (SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType <= 3)) //2015
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SUPERVISE, type, ADD);
                    }
                    else if(SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType == 4)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, type, ADD);
                    }
                    else if(( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType >= 6) &&  (SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType <= 11)) //2015
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, type, ADD);
                    }
                    else if( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType == 12) //20211201
                    {
                        NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_FEEDBACK, type, ADD); //20211201
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, ADD);
                    }
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                }
            }
            else  // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    if(( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType >= 1) &&  (SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType <= 3)) //2015
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SUPERVISE, type, REDUCE);
                    }
                    else if(SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType == 4)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, type, REDUCE);
                    }
                    else if(( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType >= 6) &&  (SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType <= 11)) //2015
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, type, REDUCE);
                    }
                    else if( SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType == 12) //20211201
                    {
                        NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_FEEDBACK, type, REDUCE); //20211201
                    }
                    else
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, REDUCE);
                    }
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                {
                    if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault  = 1;
                        }
                    }

                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault ) //如果线错误
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
        }
        break;
    case  TYPE_INTERFACE:
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if((SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType != DEVICE_WATER_PRESSURE) &&
                    (SensorAttribute[channel][addr - 1].Sensor.Module.DeviceType != DEVICE_WATER_LEVEL))
            {
                if(SensorAttribute[channel][addr - 1].bFire == 0 && (Bus[channel].ReceiveBuff[0] & 1))
                {   //  add
                    SensorAttribute[channel][addr - 1].bFire = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FIRE, TYPE_INTERFACE, ADD);
                    break;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04 ) //线故障  20230321 open
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                {
                    if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 20) > 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, TYPE_INTERFACE, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault  = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault ) //如果线错误
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, TYPE_INTERFACE, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
        }
        break;
    case TYPE_CLOSE:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 2) //1动作
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct == 0)   //
                {
//                        NeatenAlarmInfo(channel,addr,0,0,ALARM_ACT,type,ADD);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, ADD); //20220630
                }

            }
            else  // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
//                        NeatenAlarmInfo(channel,addr,0,0,ALARM_CLOSE_FAULT,type,ADD);
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x08) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }

                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, TYPE_BI_OPEN, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, TYPE_BI_OPEN, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
        }
        break;
    case TYPE_BI_CLOSE:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 1) //1动作
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct == 0)  //
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, ADD);

                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                }
            }
            else  // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE);

                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 2) //1动作
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 == 0)   //
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_CLOSE_FAULT, type, ADD); //20210910
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 1;
                }
            }
            else  // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 )
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_CLOSE_FAULT, type, REDUCE); //20210910
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 0;
                }

            }

            if(Bus[channel].ReceiveBuff[0] & 0x04) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }

                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x08) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault == 0)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, ADD); //20210910
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, REDUCE); //20210910
                    SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;

                }
            }
        }
        break;
    case  TYPE_BI_OPEN:

        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct)
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime == NORMAL_STATUS)          //0xaa
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = Timer.SecondCount;      //init
            }
            if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime, 20) > 0)
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE); //
                    }
                }
                else
                {
                    if(!SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 1;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, ADD);
                    }
                }
            }
        }
        else
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = NORMAL_STATUS;
            if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE);
            }
        }
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault2))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 2)
            {
                if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2))
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_FEEDBACK, type, ADD); //20210910
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_FEEDBACK, type, REDUCE); //20210910
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 1)
            {
                if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct) )
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    //                    SensorAttribute[channel][addr-1].bFirstTime = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, ADD);
                }
//                    SensorAttribute[channel][addr-1].DoorFaultTime = NORMAL_STATUS;
//    				if(SensorAttribute[channel][addr-1].bCloseFault)
//    				{
//    					NeatenAlarmInfo(channel,addr,ALARM_CLOSE_FAULT,type,REDUCE);
//    					SensorAttribute[channel][addr-1].bCloseFault = 0;
//    				}

            }
            else           // 动作消失
            {
                if((SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct))
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
//                    if(SensorAttribute[channel][addr-1].Sensor.Module.bOutAct)
//                    {
//                        if(SensorAttribute[channel][addr-1].DoorFaultTime == NORMAL_STATUS)            //0xaa
//                        {
//                            SensorAttribute[channel][addr-1].DoorFaultTime = Timer.SecondCount;        //init
//                        }
//                        if(SecondOver(SensorAttribute[channel][addr-1].DoorFaultTime,40) > 0)
//                        {
//    //                        if(SensorAttribute[channel][addr-1].bCloseFault == 0)
//    //                        {
//    //                            NeatenAlarmInfo(channel,addr,ALARM_CLOSE_FAULT,type,ADD);
//    //                            SensorAttribute[channel][addr-1].bCloseFault = 1;
//    //                        }
//                        }
//                    }
//                    else
//                    {
//                        SensorAttribute[channel][addr-1].DoorFaultTime = NORMAL_STATUS;
//                    }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x10) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }

                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x20) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault == 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                }
            }

            if(Bus[channel].ReceiveBuff[0] & 0x40) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLine2FaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLine2FaultTime = Timer.SecondCount;      //init
                }
//
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLine2FaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 == 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_INPUT_LINE_FAULT, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLine2FaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 )
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_INPUT_LINE_FAULT, type, REDUCE); //20210910
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x80) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLine2FaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLine2FaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLine2FaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault2 == 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OUTPUT_LINE_FAULT, type, ADD); //20210910
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault2 = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLine2FaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OUTPUT_LINE_FAULT, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault2 = 0;
                }
            }
        }
        break;
    case  TYPE_OPEN:
        //
        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct)
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime == NORMAL_STATUS)          //0xaa
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = Timer.SecondCount;      //init
            }
            if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime, 20) > 0)
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, TYPE_OPEN, REDUCE);

                    }

                }
                else
                {
                    if(!SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 1;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, ADD);
                    }
                }

            }
        }
        else
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = NORMAL_STATUS;
            if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE);
            }
        }
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, TYPE_OPEN, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, TYPE_OPEN, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }

            if(Bus[channel].ReceiveBuff[0] & 0x04) //输入线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = Timer.SecondCount;      //init
                }

                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, TYPE_OPEN, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault )
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_INLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_INPUT_LINE_FAULT, TYPE_OPEN, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                    }
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x08) //输出线状态
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                }
                if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault == 0)
                    {
                        if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, TYPE_OPEN, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
                {
                    if(SensorAttribute[channel][addr - 1].Trait & (1 << TRAIT_OUTLINE_CHECK))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OUTPUT_LINE_FAULT, TYPE_OPEN, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                    }
                }
            }
        }
        break;
    case  TYPE_SHUT:
        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct) //20230816 add
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime == NORMAL_STATUS)          //0xaa
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = Timer.SecondCount;      //init
            }
            if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime, 20) > 0)
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, TYPE_OPEN, REDUCE);

                    }

                }
                else
                {
                    if(!SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 1;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, ADD);
                    }
                }

            }
        }
        else
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.DoorFaultTime = NORMAL_STATUS;
            if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault)
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutFault = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CLOSE_FAULT, type, REDUCE);
            }
        }
        if(Bus[channel].PulseWidth == 0)
        {
            if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, TYPE_SHUT, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FEEDBACK, TYPE_SHUT, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
        }
        break;
    case TYPE_BUS_DIRVE:   //20181211
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault) && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_AC_FAULT, TYPE_BUS_DIRVE, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_AC_FAULT, TYPE_BUS_DIRVE, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_BATTERY_FAULT, TYPE_BUS_DIRVE, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_BATTERY_FAULT, TYPE_BUS_DIRVE, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 4)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SHORT, TYPE_BUS_DIRVE, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SHORT, TYPE_BUS_DIRVE, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 8)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, TYPE_BUS_DIRVE, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, TYPE_BUS_DIRVE, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 = 0;
                }
            }
        }
        break;
    case TYPE_AUTO:
        break;
    case TYPE_ACT_STOP:
//            if(Bus[channel].PulseWidth == 0)
//            {
//                if((!SensorAttribute[channel][addr-1].Sensor.Module.bInputLineFault)&&(!SensorAttribute[channel][addr-1].Sensor.Module.bInputAct)&&(!SensorAttribute[channel][addr-1].Sensor.Module.bInputAct2))
//                {
//                    return ;
//                }
//            }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 1) //20210914
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, type, ADD);
                }
            }
            else           // 动作消失
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                if(Bus[channel].ReceiveBuff[0] & 4)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 1;
                }
                else
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault = 0;
                }
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 != SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault2 = SensorAttribute[channel][addr - 1].Sensor.Module.bInputLineFault;
                    NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, type, REDUCE);
                }
//					else
//					{
//						if((SensorAttribute[channel][addr-1].Sensor.Module.bInputLineFault)
//						{
//							SensorAttribute[channel][addr-1].Sensor.Module.bInputLineFault = 0;
//							NeatenAlarmInfo(CHANNEL_GAS,addr,0,0,ALARM_ACT,type,REDUCE);
//						}
//					}

            }
            if(Bus[channel].ReceiveBuff[0] & 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 1;
                    NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, TYPE_AUTO, ADD); //20210911
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2)
                {
                    NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, TYPE_AUTO, REDUCE); //20210911
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct2 = 0;
                }
            }

        }
        break;

    case TYPE_PRESSURE:
        if(Bus[channel].PulseWidth == 0)
        {
            if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ReceiveBuff[0] & 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_AIR_PRESSURE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_AIR_PRESSURE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Module.bInputAct = 0;
                }
            }
        }
        break;
    case  TYPE_CREEPAGE_4:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            status = Bus[channel].ReceiveBuff[0];
            if(status & 0x01)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1 = 1;
                            if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] & 0x8000)
                            {
                                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_TEMP, type, ADD); //20210910
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CREEPAGE, type, ADD);
                            }
                        }
                    }
                }
            }
            if(status & 0x02)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak2)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak2 = 1;
                            if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] & 0x8000)
                            {
                                NeatenAlarmInfo(channel, addr, 0, 1, ALARM_TEMP, type, ADD);
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, addr, 0, 1, ALARM_CREEPAGE, type, ADD); //20210910
                            }
                        }
                    }
                }
            }
            if(status & 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak3)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak3 = 1;

                            if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[2] & 0x8000)
                            {
                                NeatenAlarmInfo(channel, addr, 0, 2, ALARM_TEMP, type, ADD);
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, addr, 0, 2, ALARM_CREEPAGE, type, ADD);
                            }
                        }
                    }
                }
            }
            if(status & 0x08)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak4)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak4 = 1;
                            if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[3] & 0x8000)
                            {
                                NeatenAlarmInfo(channel, addr, 0, 3, ALARM_TEMP, type, ADD);
                            }
                            else
                            {
                                NeatenAlarmInfo(channel, addr, 0, 3, ALARM_CREEPAGE, type, ADD);
                            }
                        }
                    }
                }
            }
            if(status & 0x10)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                }
            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, 0);
                }

            }
            if(status & 0x20)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, 0);
                }
            }
            if(status & 0x40)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_SENSOR_ERR, type, 0);
                }
            }
            if(status & 0x80)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 3, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 3, ALARM_SENSOR_ERR, type, 0);
                }
            }
        }
        break;
    case  TYPE_COMPLEX:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            status = Bus[channel].ReceiveBuff[0];
            if(status & 0x01)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CREEPAGE, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x02)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak2)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak2 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_CREEPAGE, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp1)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] >= SensorAttribute[channel][addr - 1].Gate8)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp1 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 2, ALARM_TEMP, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x02)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp2)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] >= SensorAttribute[channel][addr - 1].Gate8)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp2 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 3, ALARM_TEMP, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x10)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, 0);
                }

            }
            if(status & 0x20)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, 0);
                }
            }
            if(status & 0x40)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr3 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_SENSOR_ERR, type, 0);
                }
            }
            if(status & 0x80)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 3, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr4 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 3, ALARM_SENSOR_ERR, type, 0);
                }
            }
        }
        break;
    case  TYPE_CREEPAGE:
        if(0 == Bus[channel].PulseWidth)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1) && (!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2))
            {
                return ;
            }

        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
        if(!Bus[channel].BroadcastErr)
        {
            status = Bus[channel].ReceiveBuff[0];
            if(status & 0x01)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1)
                {
                    OS_Delay(8);
                    buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] >= SensorAttribute[channel][addr - 1].Sensor.Leak.Gate16)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bLeak1 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_CREEPAGE, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x02)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp1)
                {
                    OS_Delay(10);
                    buff[0] = RET_AVE + 0x80;   //返回二个字节  //20190522 ave -
                    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                    if(Bus[channel].BroadcastErr == 0)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
                        if(SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] >= SensorAttribute[channel][addr - 1].Gate8 * 10)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Leak.bTemp1 = 1;
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_TEMP, type, ADD);
                        }
                    }
                }
            }
            if(status & 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr1 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_SENSOR_ERR, type, REDUCE);
                }
            }
            if(status & 0x08)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, ADD);
                }

            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Leak.bSensorErr2 = 0;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_SENSOR_ERR, type, 0);
                }
            }
        }
        break;
    case  TYPE_TRI_VOLTAGE:
    case  TYPE_ONE_VOLTAGE:
        if(Bus[channel].PulseWidth == 0)
        {   //没有报警
            if((!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] >> 4) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_HIGH_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_HIGH_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2 = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 0x05)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] >> 4) == 0x05)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LOW_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LOW_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2 = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] >> 4) == 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_NO_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_NO_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2 = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LACK_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LACK_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] >> 4) == 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LACK_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LACK_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2 = 0;
                }
            }
            if(type == TYPE_TRI_VOLTAGE)
            {
                if((Bus[channel].ReceiveBuff[0] & 0x0f) == 3)
                {
                    if(!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage = 1;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ERR_VOLTAGE, type, ADD);
                    }
                }
                else
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ERR_VOLTAGE, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage = 0;
                    }
                }
                if((Bus[channel].ReceiveBuff[0] >> 4) == 3)
                {
                    if(!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2 = 1;
                        NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ERR_VOLTAGE, type, ADD);
                    }
                }
                else
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ERR_VOLTAGE, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2 = 0;
                    }
                }
            }
        }
        break;
    case  TYPE_TRI_CURRENT:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if(Bus[channel].ReceiveBuff[0] & 0x01) //A
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 0;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, REDUCE);
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x02) //A
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB = 0;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, REDUCE);
                }
            }
            if(Bus[channel].ReceiveBuff[0] & 0x04) //A
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC = 1;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_OVER_LOADING, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC = 0;
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_OVER_LOADING, type, REDUCE);
                }
            }
        }
        break;
    case  TYPE_ONE_VA:
        if(Bus[channel].PulseWidth == 0)
        {
            if((!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage))
            {
                return ;
            }
        }
        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] >> 4) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 0;
                }
            }
            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 0x05)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 0;
                }
            }

            if((Bus[channel].ReceiveBuff[0] & 0x0f) == 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 0;
                }
            }
        }
        break;

    case  TYPE_TRI_VA:
        if(Bus[channel].PulseWidth == 0)
        {   //没有报警
            if((        !SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
//                   && (!SensorAttribute[channel][addr - 1].Sensor.Power.bTotalOverloadErr)//20240514增加，电流过载检测
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                    && (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC)
              )

            {
                return ;
            }
        }

        OS_Delay(8);
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE2, channel);
        if(!Bus[channel].BroadcastErr)
        {
            currentGate = (SensorAttribute[channel][addr - 1].Sensor.Power.Gate16 << 16) + SensorAttribute[channel][addr - 1].Sensor.Power.Gate16L;
            currentGate >>= 18;

//			currentGate *= 2;
            diff = currentGate * 4 / 100;   //4% diff;240530

            if (!currentGate)
            {
                SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0] & 0x3f;
            }
            else
            {
                SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
            }

            if((Bus[channel].ReceiveBuff[0] & 0x07) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_HIGH_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage = 0;
                }
            }
            if(((Bus[channel].ReceiveBuff[0] >> 3)  & 0x7 ) == 0x04)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_HIGH_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_HIGH_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bHighVoltage2 = 0;
                }
            }

            if((Bus[channel].ReceiveBuff[0] & 0x07) == 0x05)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LOW_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage = 0;
                }
            }
            if(((Bus[channel].ReceiveBuff[0] >> 3) & 0x7) == 0x05)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LOW_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LOW_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLowVoltage2 = 0;
                }
            }

            if((Bus[channel].ReceiveBuff[0] & 0x07) == 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_NO_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage = 0;
                }
            }
            if(((Bus[channel].ReceiveBuff[0] >> 3) & 0x07) == 1)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_NO_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_NO_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bNoVoltage2 = 0;
                }
            }

            if((Bus[channel].ReceiveBuff[0] & 0x07) == 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LACK_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LACK_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage = 0;
                }
            }
            if(((Bus[channel].ReceiveBuff[0] >> 3) & 0x7) == 2)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LACK_VOLTAGE, type, ADD);
                }
            }
            else           // 动作消失
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_LACK_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bLackVoltage2 = 0;
                }
            }

            if((Bus[channel].ReceiveBuff[0] & 0x07) == 3)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ERR_VOLTAGE, type, ADD);
                }
            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ERR_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage = 0;
                }
            }
            if(((Bus[channel].ReceiveBuff[0] >> 3) & 0x7) == 3)
            {
                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2 = 1;
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ERR_VOLTAGE, type, ADD);
                }
            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ERR_VOLTAGE, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bErrVoltage2 = 0;
                }
            }

//			currentGate = (SensorAttribute[channel][addr - 1].Gate16<<16)+SensorAttribute[channel][addr - 1].Gate16L;
//			currentGate >>= 18;
//			currentGate *= 2;
//			diff = currentGate * 4 / 100;   //4% diff;240530

            if(((Bus[channel].ReceiveBuff[0] >> 6) & 0x3) == 1 && currentGate)
            {
                OS_Delay(10);
                buff[0] = RET_VALUE_POWER_CA + 0x80;   //返回二个字节
                MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                if(Bus[channel].BroadcastErr == 0)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];

                    if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] >= currentGate)
                    {
                        if (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 1;
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, ADD);
                        }
                    }
                    else if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] + diff < currentGate)
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA &&
                                (SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB || SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, REDUCE);
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 0;
                        }
                    }
                }
                else
                {
                    break ;
                }

                OS_Delay(10);
                buff[0] = RET_VALUE_POWER_CB + 0x80;   //返回二个字节
                MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                if(Bus[channel].BroadcastErr == 0)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];

                    if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] >= currentGate)
                    {
                        if (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB = 1;
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, ADD);
                        }
                    }
                    else if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] + diff < currentGate)
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB &&
                                (SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA || SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, REDUCE);
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB = 0;
                        }
                    }
                }
                else
                {
                    break;
                }

                OS_Delay(10);
                buff[0] = RET_VALUE_POWER_CC + 0x80;   //返回二个字节
                MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
                if(Bus[channel].BroadcastErr == 0)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];

                    if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] >= currentGate)
                    {
                        if (!SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC)
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC = 1;
                            NeatenAlarmInfo(channel, addr, 0, 2, ALARM_OVER_LOADING, type, ADD);
                        }
                    }
                    else if (SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] + diff < currentGate)
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC &&
                                (SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA || SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB))
                        {
                            NeatenAlarmInfo(channel, addr, 0, 2, ALARM_OVER_LOADING, type, REDUCE);
                            SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC = 0;
                        }
                    }
                }
                else
                {
                    break;
                }
            }
            else
            {
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA)
                {
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OVER_LOADING, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingA = 0;
                }
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB)
                {
                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingB = 0;
                }
                if(SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC)
                {
                    NeatenAlarmInfo(channel, addr, 0, 2, ALARM_OVER_LOADING, type, REDUCE);
                    SensorAttribute[channel][addr - 1].Sensor.Power.bOverLoadingC = 0;
                }
            }

//            if(((Bus[channel].ReceiveBuff[0] >> 6) & 0x3) == 1)
//            {
//                if(!SensorAttribute[channel][addr - 1].Sensor.Power.bTotalOverloadErr)
//                {
//                    SensorAttribute[channel][addr - 1].Sensor.Power.bTotalOverloadErr = 1;
//                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, ADD);
//                }
//            }
//            else
//            {
//                if(SensorAttribute[channel][addr - 1].Sensor.Power.bTotalOverloadErr)    //change bErrVoltage2->bTotalOverloadErr;240529
//                {
//                    NeatenAlarmInfo(channel, addr, 0, 1, ALARM_OVER_LOADING, type, REDUCE);
//                    SensorAttribute[channel][addr - 1].Sensor.Power.bTotalOverloadErr = 0;
//                }
//            }

        }
        break;
    case  TYPE_INDICATOR_LIGHT:
    case  TYPE_INDICATOR_LIGHT_D:
    case TYPE_FLOODLIGHT:
    case TYPE_INDICATOR_FLOOR:
    case TYPE_INDICATOR_FLOOR_D://20211116
        if(!SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault)
        {
            if(Bus[channel].PulseWidth)
            {
                OS_Delay(8);
                MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
                if(!Bus[channel].BroadcastErr)
                {
                    SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
                    if(Bus[channel].ReceiveBuff[0] & 0x08) //输出线状态
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime == NORMAL_STATUS)          //0xaa
                        {
                            SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = Timer.SecondCount;      //init
                        }
                        if(SecondOver(SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime, 40) > 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LIGHT_ERR, type, ADD);
                            SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 1;
                        }
                    }
                }
            }
        }
        else
        {
            if(Bus[channel].PulseWidth == 0)
            {
                OS_Delay(8);
                MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_VALUE1, channel);
                if(!Bus[channel].BroadcastErr)
                {
                    SensorAttribute[channel][addr - 1].Status = Bus[channel].ReceiveBuff[0];
                    if(Bus[channel].ReceiveBuff[0] == 0) //输出线状态
                    {
                        SensorAttribute[channel][addr - 1].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_LIGHT_ERR, type, REDUCE);
                        SensorAttribute[channel][addr - 1].Sensor.Module.bOutLineFault = 0;
                    }
                }
            }
        }
        break;
    default:
        break;
    }

    return;
}




void MBusCheckUnProgram(uint8 addr, uint8 channel)
{
//	SensorAttribute[channel][addr-1].SensorType
    if(Bus[channel].BroadcastErr == 0)          //return,
    {
        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount++ >= 3 + 4) //由于未编，先用之计次数
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount = 20;
            if(SensorAttribute[channel][addr - 1].bActive == 0)
            {
                SensorAttribute[channel][addr - 1].bProgram = 0;
                SensorAttribute[channel][addr - 1].bActive = 1;
                SensorAttribute[channel][addr - 1].bFault = 1;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_UNPROG, SensorAttribute[channel][addr - 1].SensorType, ADD); //20230715
            }
        }
    }
    else
    {
        if(Bus[channel].RecPatrolOk)
        {
//            Bus[channel].RecPatrolOk = 0;//20201223
            return ;
        }
        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount )
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount--;
        }
        else
        {
            if(SensorAttribute[channel][addr - 1].bFault && SensorAttribute[channel][addr - 1].bActive)
            {
                SensorAttribute[channel][addr - 1].bActive = 0;
                SensorAttribute[channel][addr - 1].bFault = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_UNPROG, TYPE_NO, REDUCE);
            }
//            SensorAttribute[channel][addr - 1].bActive = 0;
//            SensorAttribute[channel][addr - 1].bFault = 0;

            SensorAttribute[channel][addr - 1].Isolate = TRAIT_UNCHECK;
//                SensorAttribute[channel][addr - 1].bSendTypeVerify = 1;

        }
    }
}
//根据命令的类型进行相应的处理，第一级
uint8 MBusManageCommandData(uint8 addr, uint8 channel, uint8 cmd)
{
    uint8 end = 0;
    uint8 i;
    uint8 buff[50];
    if(channel >= LOOP_MAX)
    {
        channel = 0;
    }
    if(addr > ADDR_MAX || addr == 0)
    {
        addr = 1;
    }
    if(SensorAttribute[channel][addr - 1].bProgram == 0) //.SensorType == TYPE_NO)
    {
        if(SensorAttribute[channel][addr - 1].Isolate == TRAIT_UNCHECK) //20230715 add
        {
            return 1;
        }
        else
        {
            MBusCheckUnProgram(addr, channel);
        }
    }
    else
    {
        MBusCheckComFault(addr, channel);
    }
    if(cmd != CMD_BUSM_NULL)
    {
        if(cmd == CMD_BUSM_DISPLAY_SEND_ALARM)
        {
            Bus[channel].State = MBUS_SEND_ALARM;
        }

        else if(cmd == CMD_BUSM_CONTROL)
        {
            Bus[channel].State = MBUS_SEND_CONTROL;
        }
        else if(cmd == CMD_BUSM_PATROL)
        {
            Bus[channel].State = MBUS_SEND_PATROL;
        }
    }
    switch(Bus[channel].State)
    {
    case MBUS_SEND_TYPE_CHECK:
        MBusCheckModuType(addr, channel);
        end = 1;
        break;
    case MBUS_SEND_TRAIT:
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendTrait = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_ASK_VERSION:   //clear sensor led
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendAskVersion = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_TIME:   //20210428 add
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendTime = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_GATE16:
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendGate16 = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_GATE16L:
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendGate16L = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_GATE8:
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendGate8 = 0;
        }
        end = 1;
        break;
    case MBUS_SEND_ASK_AVE://20240125 add
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].bSendAskValueAve = 0;
            SensorAttribute[channel][addr - 1].Sensor.Smoke.Average = Bus[channel].ReceiveBuff[0];
            if((SensorAttribute[channel][addr - 1].Sensor.Smoke.Average + System.SmokeGate) >= 168) //20240125 add
            {
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_OLD, SensorAttribute[channel][addr - 1].SensorType, ADD);
            }
        }
        end = 1;
        break;
    case MBUS_SEND_ALARM:
        if(!Bus[channel].BroadcastErr)
        {
            SensorAttribute[channel][addr - 1].Sensor.Display.FaultCount = 0;
//                    if((SensorAttribute[channel][addr-1].Trait & 0x40) == 0)
            if(Bus[channel].NoteVerify != Bus[channel].ReceiveBuff[0])//||((SensorAttribute[channel][addr-1].Trait & 0x40) == 0))//20210908
            {
                OS_Delay(8);
                for(i = 0; i < 5; i++)
                {
                    buff[i] = Bus[channel].Display.SendBuff[16 + i];//20211102
                }
                MBusCommunionCommand(addr, buff, CMD_BUSM_DISPLAY_NOTE1, channel);
                if(!Bus[channel].BroadcastErr)
                {
                    OS_Delay(8);
                    for(i = 0; i < 5; i++)
                    {
                        buff[i] = Bus[channel].Display.SendBuff[21 + i];
                    }
                    MBusCommunionCommand(addr, buff, CMD_BUSM_DISPLAY_NOTE2, channel);
                    if(!Bus[channel].BroadcastErr)
                    {
                        OS_Delay(8);
                        for(i = 0; i < 5; i++)
                        {
                            buff[i] = Bus[channel].Display.SendBuff[26 + i];
                        }
                        MBusCommunionCommand(addr, buff, CMD_BUSM_DISPLAY_NOTE3, channel);
                        if(!Bus[channel].BroadcastErr)
                        {
                            OS_Delay(8);
                            for(i = 0; i < 5; i++)
                            {
                                buff[i] = Bus[channel].Display.SendBuff[31 + i];
                            }
                            MBusCommunionCommand(addr, buff, CMD_BUSM_DISPLAY_NOTE4, channel);
                            if(!Bus[channel].BroadcastErr)
                            {
                                if(++SensorAttribute[channel][addr - 1].Sensor.Display.FireHead > SHARE_LINK_MAX)
                                {
                                    SensorAttribute[channel][addr - 1].Sensor.Display.FireHead = 0;
                                }
                                end = 1;
                            }
                        }
                    }
                }
            }
            else
            {
                if(++SensorAttribute[channel][addr - 1].Sensor.Display.FireHead > SHARE_LINK_MAX)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Display.FireHead = 0;
                }
                end = 1;
            }
        }
        else
        {
            if(SensorAttribute[channel][addr - 1].Sensor.Display.FaultCount++ > 6)
            {
                SensorAttribute[channel][addr - 1].Sensor.Display.FaultCount = 8;
                if(SensorAttribute[channel][addr - 1].bFault == 0)
                {
                    SensorAttribute[channel][addr - 1].bFault = 1;
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_FAULT, SensorAttribute[channel][addr - 1].SensorType, ADD);
                }
            }

        }
        end = 1;
        break;

    case MBUS_SEND_PATROL:   //巡检
        if(!Bus[channel].BroadcastErr)    //have return ,indicate patrol is successful
        {
            SensorAttribute[channel][addr - 1].bSendPatrol = 0;     //清巡检状态
            MBusManageSensorInfo(addr, channel);
        }
        end = 1;
        break;
    //       case CMD_SET_LED:
    //                break;
    case MBUS_SEND_CONTROL:
        if(!Bus[channel].BroadcastErr)
        {
            if(SensorAttribute[channel][addr - 1].SensorType == TYPE_INOUTPUT)
            {
                OS_Delay(20);
            }
            SensorAttribute[channel][addr - 1].bSendControlByte = 0;
            if(SensorAttribute[channel][addr - 1].bDelay)
            {
                SensorAttribute[channel][addr - 1].bDelay = 0;
                NeatenAlarmInfo(channel, addr, 0, 0, ALARM_DELAY, SensorAttribute[channel][addr - 1].SensorType, 0);
            }
            if(SensorAttribute[channel][addr - 1].Sensor.Module.ControlByte & 0x01) //20200716
            {

                SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct = 1;
                if(SensorAttribute[channel][addr - 1].SensorType != TYPE_HYDRANT)
                {
                    if(SensorAttribute[channel][addr - 1].SensorType == TYPE_BI_OPEN)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 1);
                        NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 1);
                    }
                    else if((SensorAttribute[channel][addr - 1].SensorType <= TYPE_INDICATOR_FLOOR_D) && (SensorAttribute[channel][addr - 1].SensorType >= TYPE_INDICATOR_LIGHT))
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][addr - 1].SensorType, 1);
                    }

                    else
                    {
                        if((System.Type == TYPE_GAS_MODULE) && (SensorAttribute[channel][addr - 1].SensorType == TYPE_SOUND_LIGHT)) //20210911
                        {
                            NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 1);
                        }
                        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_LAMP)
                        {
                            NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 1);
                        }
                        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_ACT_STOP) //20210913
                        {
//									NeatenAlarmInfo(CHANNEL_GAS,addr,0,0,ALARM_ACT,TYPE_AUTO,1);
                        }
                        else
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 1);
                        }
                    }
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct = 0;
                if(SensorAttribute[channel][addr - 1].SensorType != TYPE_HYDRANT)
                {
                    if(SensorAttribute[channel][addr - 1].SensorType == TYPE_BI_OPEN)
                    {
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 0);
                        NeatenAlarmInfo(channel, addr, 0, 1, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 0);
                    }
                    else if((SensorAttribute[channel][addr - 1].SensorType <= TYPE_INDICATOR_FLOOR_D) && (SensorAttribute[channel][addr - 1].SensorType >= TYPE_INDICATOR_LIGHT))
                    {
                        if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct2 == 0)
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][addr - 1].SensorType, 0);
                        }
                    }
                    else
                    {
                        if((System.Type == TYPE_GAS_MODULE) && (SensorAttribute[channel][addr - 1].SensorType == TYPE_SOUND_LIGHT)) //20210911
                        {
                            NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 0);
                        }
                        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_LAMP)
                        {
                            NeatenAlarmInfo(CHANNEL_GAS, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 0);
                        }
                        else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_ACT_STOP) //20210913
                        {
//									NeatenAlarmInfo(CHANNEL_GAS,addr,0,0,ALARM_ACT,TYPE_AUTO,0);
                        }
                        else
                        {
                            NeatenAlarmInfo(channel, addr, 0, 0, ALARM_ACT, SensorAttribute[channel][addr - 1].SensorType, 0); //2017
                        }
                    }
                }
            }

            if(SensorAttribute[channel][addr - 1].Sensor.Module.ControlByte & 0x02) //20200716
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct2 = 1;
                if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
                {
//                            NeatenAlarmInfo(channel| (1<<5),addr,0,ALARM_EMERGENCY,SensorAttribute[channel][addr-1].SensorType,1);
                    NeatenAlarmInfo(channel, addr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][addr - 1].SensorType, 1);
                }
            }
            else
            {
                SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct2 = 0; //20200715
                if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
                {
                    if(SensorAttribute[channel][addr - 1].Sensor.Module.bOutAct == 0)
                    {
//                                NeatenAlarmInfo(channel|(1<<5),addr,0,ALARM_EMERGENCY,SensorAttribute[channel][addr-1].SensorType,0);
                        NeatenAlarmInfo(channel, addr, 0, 0, ALARM_EMERGENCY, SensorAttribute[channel][addr - 1].SensorType, 0); //20201209
                    }
                }
            }


            if(Bus[channel].ControlHead != Bus[channel].ControlTail)
            {
                if(Bus[channel].NumberBak >= ADDR_MAX)
                {
                    if(++Bus[channel].ControlHead >= ADDR_MAX)
                    {
                        Bus[channel].ControlHead = 0;
                    }
                    //                        Bus[channel].NeedFastAlarm = 0;
                    //                        return 0;
                }
                else
                {
                    if(++Bus[channel].ControlHead >= ADDR_MAX)
                    {
                        Bus[channel].ControlHead = 0;
                    }
                }
            }
            Bus[channel].State = MBUS_SEND_PATROL;
            end = 1;
            break;
        }
        else
        {
            if(SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead]].bFault)   //20190830
            {
                Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlBuff[Bus[channel].ControlHead];
                Bus[channel].ActCount = 0;
                if(++Bus[channel].ControlHead >= ADDR_MAX)
                {
                    Bus[channel].ControlHead = 0;
                }
                if(++Bus[channel].ControlTail >= ADDR_MAX)//20200715 reduce
                {
                    Bus[channel].ControlTail = 0;
                }
            }
            else
            {
                if(++Bus[channel].ActCount >= 3)
                {
                    Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlBuff[Bus[channel].ControlHead];
                    if(++Bus[channel].ControlHead >= ADDR_MAX)
                    {
                        Bus[channel].ControlHead = 0;
                    }
                    if(++Bus[channel].ControlTail >= ADDR_MAX)
                    {
                        Bus[channel].ControlTail = 0;
                    }
                    Bus[channel].ActCount = 0;

                }
            }
            Bus[channel].State = MBUS_SEND_PATROL;
            end = 1;
        }
        break;
    default:
        end = 1;
        break;
    }

    return end;
}


uint8 MBusFastFireAlarm(uint8 channel)
{
    uint8 fastFireAddr = 0;
    uint8 i, j;
    uint8 buff[10];
//    uint8 find = 0;
//    uint8 trait = 0;
//    union display_un  display;
    union display_un_h  hDisplay;
    union display_un_addr  aDisplay;
    //每10次巡检，进行一次快速报警
    if(++Bus[channel].PatrolCount >= 10)
    {
        Bus[channel].PatrolCount = 0;
        OS_Delay(20);
        MBusCommunionCommand(0, buff, CMD_BUSM_QUERY_ALARM, channel); //快速报警
        OS_Delay(10);
        if(!Bus[channel].BroadcastErr)
        {
            fastFireAddr = Bus[channel].ReceiveBuff[0];
            if(fastFireAddr != 0)
            {
                if((SensorAttribute[channel][fastFireAddr - 1].Isolate == TRAIT_BAK) || (SensorAttribute[channel][fastFireAddr - 1].Isolate == TRAIT_ACTIVE)) //如果没有屏蔽
                {
                    Bus[channel].NumberBak = fastFireAddr;
                    Bus[channel].FastBuff[0] = 0;
                    Bus[channel].FastBuff[1] = 0;
                    if(SensorAttribute[channel][fastFireAddr - 1].bSendTypeVerify)
                    {
                        Bus[channel].FastBuff[0] = buff[0] = RET_DEVICE_TYPE + 0x40;;
                        Bus[channel].FastCmd = CMD_BUSM_RETURN_MEMORY;
                        buff[0] = Bus[channel].FastBuff[0];
                        buff[1] = Bus[channel].FastBuff[1];
                        buff[2] = Bus[channel].FastBuff[2];
                        buff[3] = Bus[channel].FastBuff[3];
                        MBusCommunionCommand(Bus[channel].NumberBak, buff, Bus[channel].FastCmd, channel);  //准备数据
                        MBusManageCommandData(Bus[channel].NumberBak, channel, Bus[channel].FastCmd);      //要发送的数据是否处理完毕,
                        OS_Delay(8);
                        if(SensorAttribute[channel][fastFireAddr - 1].bSendTypeVerify == 0)
                        {
                            Bus[channel].FastCmd = CMD_BUSM_PATROL;
                        }
                        else
                        {
                            return 0;//20190905 add
                        }

                    }
                    else
                    {
                        Bus[channel].FastCmd = CMD_BUSM_PATROL;
                    }
                }
                return 1;
            }
            else
            {
                return 0;
            }
        }
//		else if (Bus[channel].DisplayDataReady)
//		{
        else
        {
            Bus[channel].DisplayAlarmType = 0;
            for(i = 0; i < Bus[channel].DisplayNum; i++)
            {
//                find = 0;
//                trait = 0;
                if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].bFault)//if display err ,donot send fire alarm
                {
                    continue;
                }
                if(SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead != System.ShareLinkTail)
                {
                    if(System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.AlarmType == ALARM_FIRE)
                    {
//                        trait = SensorAttribute[channel][Bus[channel].DisplayArray[i]].Trait;  //20190310
//                        if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FIREZONE_SAME) && (SensorAttribute[channel][Bus[channel].DisplayArray[i]].FireZone == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone))
                        if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FIREZONE_SAME)
                                && (GetFireZone(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FIREZONE_CORRELATE)
                                && ((GetFireZone(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone)
                                    || (GetFireZone(channel, Bus[channel].DisplayArray[i]) == (System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone + 1))
                                    || ((GetFireZone(channel, Bus[channel].DisplayArray[i]) + 1)  == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone)))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FIREZONE_HALF)
                                && (GetFireZone(channel, Bus[channel].DisplayArray[i]) / 100 == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone / 100))
                        {   //20230627 change to
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FIREZONE_ANY) && (0 != System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.FireZone))
                        {   //20230627 add to
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == FLOOR_CORRELATE)
                                && ((GetFloor(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Floor)
                                    || (GetFloor(channel, Bus[channel].DisplayArray[i]) == (System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Floor + 1))
                                    || ((GetFloor(channel, Bus[channel].DisplayArray[i]) + 1)  == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Floor)))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == UNIT_SAME)
                                && (GetBuilding(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Building)
                                && (GetUnit(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Unit))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == BUIILDING_SAME) &&
                                (GetBuilding(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.Building))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
                        }
                        else if((SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.Area == SMOKEZONE_SAME)
                                && (GetSmokeZone(channel, Bus[channel].DisplayArray[i]) == System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Stru.SmokeZone))
                        {
                            Bus[channel].DisplayAlarmType = ALARM_FIRE;
                            Bus[channel].FireAddr = Bus[channel].DisplayArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].Display.SendBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].DisplayArray[i]].Sensor.Display.FireHead].Array[j];
                            }
                            break;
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
            }
            if(Bus[channel].DisplayAlarmType == ALARM_FIRE)
            {
//                if((trait&0xc0) == 0x40)
//                {
//                    System.DisplayAskBusy = 0;
//                }
//                else
//                {

                if(System.DisplayAskBusy)
                {
                    return 0;
                }
                else
                {
                    OS_EnterRegion();
//						OS_EnterNestableInterrupt(); // 20190310
                    System.DisplayAskBusy = 1;  //
                    for(j = 0; j < 16; j++)
                    {
                        System.DisplayBuff[j] = Bus[channel].Display.SendBuff[j];
                    }
//						OS_LeaveNestableInterrupt(); //20190310
                    OS_LeaveRegion();
                }
                OS_EVENT_Reset(&System.EventDisplayRecOk);
                if(0 == OS_EVENT_WaitTimed(&System.EventDisplayRecOk, 20)) //20190310
                {
                    for(j = 0; j < 20; j++) //20211102
                    {
                        Bus[channel].Display.SendBuff[j + 16] = System.DisplayNote[j];//20211008
                    }
//						Bus[channel].NoteVerify = System.DisplayNote[20];   //2021112
                    System.DisplayAskBusy = 0;  //
                }
                else
                {
                    Bus[channel].NoteVerify = 0;
                    System.DisplayAskBusy = 0;  //
                    return 0;
                }
//                }
                Bus[channel].NumberBak = Bus[channel].FireAddr;
//				if((trait&0xc0) == 0x80)//20211008
//				{
//					Bus[channel].FastCmd = CMD_BUSM_SEND_ALARM;//20211008
//					hDisplay.Stru.AlarmType = 1;
//					if(Bus[channel].DisplaySendBuff[1] == TYPE_SMOKE)
//					{
//						hDisplay.Stru.SensorType = 1;
//					}
//					else if(Bus[channel].DisplaySendBuff[1] == TYPE_TEMP)
//					{
//						hDisplay.Stru.SensorType = 2;
//					}
//					else if(Bus[channel].DisplaySendBuff[1] == TYPE_HAND)
//					{
//						hDisplay.Stru.SensorType = 3;
//					}
//					else if(Bus[channel].DisplaySendBuff[1] == TYPE_INTERFACE)
//					{
//						if(Bus[channel].DisplaySendBuff[7] == 1)
//						{
//						   hDisplay.Stru.SensorType = 1;
//						}
//						else if(Bus[channel].DisplaySendBuff[7] == 2)
//						{
//							hDisplay.Stru.SensorType = 2;
//						}
//						else if(Bus[channel].DisplaySendBuff[7] == 3)
//						{
//							hDisplay.Stru.SensorType = 3;
//						}
//						else
//						{
//							hDisplay.Stru.SensorType = 4;
//						}
//					}
//					else if(Bus[channel].DisplaySendBuff[1] == TYPE_INPUT)
//					{
//						hDisplay.Stru.SensorType = 5;
//					}
//					else
//					{
//						hDisplay.Stru.SensorType = 4;
//					}
//					hDisplay.Stru.Hour = Bus[channel].DisplaySendBuff[8];
//					hDisplay.Stru.Minute = Bus[channel].DisplaySendBuff[9];
//					hDisplay.Stru.Channel = Bus[channel].DisplaySendBuff[2];//20211008
//					hDisplay.Stru.Address = Bus[channel].DisplaySendBuff[3];
//					Bus[channel].FastBuff[0] = hDisplay.Array[0];
//					Bus[channel].FastBuff[1] = hDisplay.Array[1];
//					Bus[channel].FastBuff[2] = hDisplay.Array[2];
//					Bus[channel].FastBuff[3] = hDisplay.Array[3];
//
//				}
//				else
                {
                    Bus[channel].FastCmd = CMD_BUSM_DISPLAY_SEND_ALARM;
                    hDisplay.Stru.AlarmType = 1;
                    if(Bus[channel].Display.Stru.SensorType == TYPE_SMOKE)
                    {
                        hDisplay.Stru.SensorType = 1;
                    }
                    else if(Bus[channel].Display.Stru.SensorType == TYPE_TEMP)
                    {
                        hDisplay.Stru.SensorType = 2;
                    }
                    else if(Bus[channel].Display.Stru.SensorType == TYPE_HAND)
                    {
                        hDisplay.Stru.SensorType = 3;
                    }
                    else if(Bus[channel].Display.Stru.SensorType == TYPE_INTERFACE)
                    {
                        if(Bus[channel].Display.Stru.DeviceType == 1)
                        {
                            hDisplay.Stru.SensorType = 1;
                        }
                        else if(Bus[channel].Display.Stru.DeviceType == 2)
                        {
                            hDisplay.Stru.SensorType = 2;
                        }
                        else if(Bus[channel].Display.Stru.DeviceType == 3)
                        {
                            hDisplay.Stru.SensorType = 3;
                        }
                        else
                        {
                            hDisplay.Stru.SensorType = 4;
                        }
                    }
                    else if(Bus[channel].Display.Stru.SensorType == TYPE_INPUT)
                    {
                        hDisplay.Stru.SensorType = 5;
                    }
                    else
                    {
                        hDisplay.Stru.SensorType = 4;
                    }
                    hDisplay.Stru.Hour = Bus[channel].Display.Stru.Hour;
                    hDisplay.Stru.Minute = Bus[channel].Display.Stru.Minute;


//					if(trait&0x40)//20190311
//					{
//						hDisplay.Stru.Address = Bus[channel].Display.Stru.FireZone/256;
//						hDisplay.Stru.Channel = Bus[channel].Display.Stru.FireZone%256;
////						display.Stru.Block = Bus[channel].Display.SendBuff[4] + Bus[channel].Display.SendBuff[5]* 256;
//					}
//					else
//					{
                    hDisplay.Stru.Address = Bus[channel].Display.Stru.Address;
                    hDisplay.Stru.Channel = Bus[channel].Display.Stru.Channel;
//						display.Stru.Block = Bus[channel].Display.SendBuff[2] + Bus[channel].Display.SendBuff[3]* 256;//channel addr
//					}


                    Bus[channel].FastBuff[0] = hDisplay.Array[0];
                    Bus[channel].FastBuff[1] = hDisplay.Array[1];
                    Bus[channel].FastBuff[2] = hDisplay.Array[2];
                    Bus[channel].FastBuff[3] = hDisplay.Array[3];

                    aDisplay.Stru.Building = Bus[channel].Display.Stru.Building;
                    aDisplay.Stru.Unit = Bus[channel].Display.Stru.Unit;
                    aDisplay.Stru.Floor = Bus[channel].Display.Stru.Floor;
                    aDisplay.Stru.Channel = Bus[channel].Display.Stru.Channel;
                    aDisplay.Stru.Addr = Bus[channel].Display.Stru.Address;

                    Bus[channel].Display.SendBuff[16] = aDisplay.Array[0];
                    Bus[channel].Display.SendBuff[17] = aDisplay.Array[1];
                    Bus[channel].Display.SendBuff[18] = aDisplay.Array[2];
                    Bus[channel].Display.SendBuff[19] = aDisplay.Array[3];
                    Bus[channel].NoteVerify = GetCRC(&Bus[channel].Display.SendBuff[16], 20) % 256;


//					for(j = 0;j < 16;j++)   //test  song jian yong
//					{
//						Bus[channel].Display.SendBuff[16 + j] = Bus[channel].Display.SendBuff[j + 20];
//					}
//					Bus[channel].Display.SendBuff[32] = 0;
//					Bus[channel].Display.SendBuff[33] = 0;
//					Bus[channel].Display.SendBuff[34] = 0;
//					Bus[channel].Display.SendBuff[35] = 0;
                }
                return 1;
            }
            else
            {
                OS_Delay(5);
                return 0;
            }
        }
    }
    else if(Bus[channel].PatrolCount <= 7)
    {
        if(Bus[channel].ControlTail != Bus[channel].ControlHead)
        {
            if(SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead] - 1].bFault)
            {
                Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlBuff[Bus[channel].ControlHead];
                if(++Bus[channel].ControlHead >= ADDR_MAX)
                {
                    Bus[channel].ControlHead = 0;
                }
                if(++Bus[channel].ControlTail >= ADDR_MAX)
                {
                    Bus[channel].ControlTail = 0;
                }
                return 0;
            }
            OS_Delay(10);
            if((SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead] - 1].Isolate == TRAIT_BAK ) || (SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead] - 1].Isolate == TRAIT_ACTIVE )) //巡检相应的探测器
            {
                Bus[channel].NumberBak = Bus[channel].ControlBuff[Bus[channel].ControlHead];
                Bus[channel].FastBuff[0] = SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead] - 1].Sensor.Module.ControlByte;
                Bus[channel].FastBuff[1] = 0;
                Bus[channel].FastCmd = CMD_BUSM_CONTROL;
                return 1;
            }
            else
            {
                if(++Bus[channel].ControlHead >= ADDR_MAX)
                {
                    Bus[channel].ControlHead = 0;
                }
                return 0;
            }
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

// ********************************************************************
// *  函数名：      BusPatrol
// *  创建日期：    2014年11月18日
// *  函数功能：    系统巡检，处理所有控制器的功能。
// *  修改日期：    2014年11月18日
// *  输入参数：    channel  select loop
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusBusPatrol(uint8 channel)//总线巡检
{
    uint8 end;
    uint8 buff[20];
    FeedWatchDog();
    if(0 == Bus[channel].NumberMain)
    {
        Bus[channel].NumberMain = 1;                         //防止出错
    }

    if(0 == MBusFastFireAlarm(channel))       //是否有要快速报警的部件，如果有，放在Bus[channel].NumberBak中
        //if(1)       //是否有要快速报警的部件，如果有，放在Bus[channel].NumberBak中
    {
        Bus[channel].NumberBak = Bus[channel].NumberMain;
        while(1)
        {
//			if(Bus[channel].Null)//20230715 add
//			{
//				MBusOutEnable(ON,channel);
//				MBusOutput(MBUS_LOW,channel);
//				OS_Delay(5);
//			}
            if((TRAIT_ACTIVE == SensorAttribute[channel][Bus[channel].NumberMain - 1].Isolate) || (TRAIT_BAK == SensorAttribute[channel][Bus[channel].NumberMain - 1].Isolate)) //如果屏蔽了
            {
                Bus[channel].NumberBak = Bus[channel].NumberMain;
                Bus[channel].LoopCount = 0;
                break;
            }
            else
            {
                Bus[channel].NumberMain++;
                if(Bus[channel].NumberMain > ADDR_MAX)
                {
                    Bus[channel].NumberMain = 1;
                    Bus[channel].LoopCount++;
                    if(Bus[channel].LoopCount++ > 10)    //used for acitve check
                    {
                        Bus[channel].LoopCount = 3;
                    }
                }
                if(Bus[channel].Null)
                {
//                    MBusOutEnable(ON, channel, System.bNetMode);
//                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(5);
                }
                else
                {
                    MBusCommunionCommand(0, buff, CMD_BUSM_PATROL, channel);  //准备数据
                }
                return ;
            }
        }

        MBusCommunionCommand(Bus[channel].NumberBak, buff, CMD_BUSM_NULL, channel);  //准备数据

        if(MBusManageCommandData(Bus[channel].NumberBak, channel, CMD_BUSM_NULL))      //要发送的数据是否处理完毕,
        {
            end = END;
        }
        else
        {
            end = 0;
        }
    }
    else
    {
        buff[0] = Bus[channel].FastBuff[0];
        buff[1] = Bus[channel].FastBuff[1];
        buff[2] = Bus[channel].FastBuff[2];
        buff[3] = Bus[channel].FastBuff[3];
        MBusCommunionCommand(Bus[channel].NumberBak, buff, Bus[channel].FastCmd, channel);  //准备数据
        if(MBusManageCommandData(Bus[channel].NumberBak, channel, Bus[channel].FastCmd))      //要发送的数据是否处理完毕,
        {
            end = END;
        }
        else
        {
            end = 0;
        }
    }
    if(end == END)
    {
        if(Bus[channel].NumberMain == Bus[channel].NumberBak)
        {
            Bus[channel].NumberMain++;
        }
        if(Bus[channel].NumberMain > ADDR_MAX)
        {
            Bus[channel].NumberMain = 1;
        }
        Bus[channel].NumberBak = 0;
    }
    return;
}

uint8 MBusSetSensorLed(uint8 addr, uint8 sta, uint8 channel)
{
    uint8 buff[2];
    if(sta)
    {
        OS_Delay(10);
        buff[0] = 0x01;
        MBusCommunionCommand(addr, buff, CMD_BUSM_SET_LED, channel);
    }
    else
    {
        OS_Delay(10);
        buff[0] = 0x00;
        MBusCommunionCommand(addr, buff, CMD_BUSM_SET_LED, channel);
    }
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        return 0;
    }
}

uint8 MBusSetSensorProg(uint8 addr, uint8 sta[], uint8 channel) //20201031
{
    uint8 buff[20];
    uint8 i;
    if(sta[0] > 128)   //20211220 32 change to 128
    {
        return 2;   //超限
    }
    OS_Delay(10);
    buff[0] = /*(channel << 5) + */sta[0];  //biaoqian
    for(i = 1; i <= 8; i++)
    {
        buff[i] = sta[i];
    }

    MBusCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        OS_Delay(10);
        MBusCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
        if(!Bus[channel].BroadcastErr)
        {
            return  1;
        }
        else
        {
            return 0;
        }
    }
}

uint8 MBusQuerySensorHistory(uint8 channel, uint8 addr, uint8 sta[]) //20201031
{
//	uint16 dat;
    uint8 buff[20];
//    uint8 i;
    OS_Delay(10);
    buff[0] = sta[0];  //
    buff[1] = sta[1];
    MBusCommunionCommand(addr, buff, CMD_BUSM_QUERY_HISTORY, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        return 0;
    }
}

uint8 MBusReturnSensorProg(uint8 channel, uint8 addr, uint8 sta[]) //20201031
{
//	uint16 dat;
    uint8 buff[20];
//    uint8 i;
    OS_Delay(10);
    buff[0] = sta[0];  //
    buff[1] = sta[1];
    MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_PROG, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        return 0;
    }
}



uint8 InitAllBusBoard(void)
{

    for(int i = 0; i < LOOP_MAX; i++)
    {

        MBusOutEnable(OFF, i, System.bNetMode);
//    MBusOutput(MBUS_LOW, i, System.bNetMode);
    }
//	BusInit(0);
//	BusInit(1);
//    BusOutput(HIGH,0);
//    BusOutput(HIGH,1);
    return 1;
}



// ********************************************************************
// *  函数名：      LearnSelf
// *  创建日期：    2015年04月03日
// *  函数功能：    在8的倍数整点时，命令控制器计算平均值 ，8小时一次
// *  修改日期：    2015年04月03日
// *  输入参数：    无
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusLearnSelf(uint8 channel, uint8 data) //20230919 add data
{
    uint8 buff[10];
    buff[0] = data;
    OS_Delay(8);
    MBusCommunionCommand(data, buff, CMD_BUSM_LEARN, channel);   //clear alarm broadcast command

}

// ********************************************************************
// *  函数名：      LearnSelf
// *  创建日期：    2015年04月03日
// *  函数功能：    在8的倍数整点时，命令控制器计算平均值 ，8小时一次
// *  修改日期：    2015年04月03日
// *  输入参数：    无
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusAdjustSensor(uint8 channel, uint8 data)
{
    uint8 buff[10];
    uint8 i;
    buff[0] = data;
    for(i = 0; i < 4; i++)
    {
        OS_Delay(8);
        MBusCommunionCommand(0, buff, CMD_BUSM_ADJUST, channel);   //clear alarm broadcast command
    }
}


// ********************************************************************
// *  函数名：      LearnSelf
// *  创建日期：    2015年04月03日
// *  函数功能：    在8的倍数整点时，命令控制器计算平均值 ，8小时一次
// *  修改日期：    2015年04月03日
// *  输入参数：    无
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void MBusInterval(uint8 channel, uint8 onOff)
{
    uint8 buff[10];
    uint8 i;
    if(onOff)
    {
        buff[0] = 4;//6;//bit2输出,1光，0声
    }
    else
    {
        OS_Delay(8);//20190902
        buff[0] = 0;
        MBusCommunionCommand(0, buff, CMD_BUSM_INTERVAL, channel);   //clear alarm broadcast command
        buff[0] = 3;
    }
    for(i = 0; i < 2; i++)
    {
        OS_Delay(8);
        MBusCommunionCommand(0, buff, CMD_BUSM_INTERVAL, channel);   //clear alarm broadcast command
    }
}




// ********************************************************************
// *  函数名：      MBusHydrantActLedLookup
// *  创建日期：    2015年04月03日
// *  函数功能：
// *  修改日期：    2021年10月03日
// *  输入参数：    无
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
uint8 MBusHydrantActLedLookup(union un_alarm alarm, uint8 controller, uint8 channel, uint8 addr, uint8 actClass, uint8 alarmType)
{
    uint8 fig1 = 0;
    if(alarm.Stru.AlarmType != alarmType)
    {
        return 0;
    }
    switch(actClass)
    {
    case FIREZONE_SAME:
        if(alarm.Stru.FireZone != GetFireZone(channel, addr))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case FIREZONE_ANY: //20230205
        if(alarm.Stru.Floor != GetFloor(channel, addr))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case UNIT_SAME:
        if(alarm.Stru.Unit != GetUnit(channel, addr))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case BUIILDING_SAME:
        if(alarm.Stru.Building != GetBuilding(channel, addr))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case SMOKEZONE_SAME:
        if(alarm.Stru.SmokeZone != GetSmokeZone(channel, addr))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case FIREZONE_CORRELATE:
        if(    (alarm.Stru.FireZone != GetFireZone(channel, addr))
                && (alarm.Stru.FireZone != GetFireZone(channel, addr) + 1)
                && (alarm.Stru.FireZone + 1 != GetFireZone(channel, addr)))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
        break;
    case FLOOR_CORRELATE:
        if((alarm.Stru.Floor != GetFloor(channel, addr)) && (alarm.Stru.Floor != GetFloor(channel, addr) + 1) && (alarm.Stru.Floor + 1 != GetFloor(channel, addr)))
        {
            return 0;
        }
        if(alarm.Stru.DeviceType == 1 )
        {
            fig1 = 1;
            break;
        }
    default:
        break;
    }
    if(fig1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


uint8 FindAnyAlarmByFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                return 1;
            }
        }
    }
    return 0;
}
uint8 FindAnySensorByFireZone(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByFireZone(union un_alarm alarm, uint8 alarmType, uint8 device, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                {
                    if (DEVICE_TEMP_VALVE == device)
                    {
                        if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                    else
                    {
                        return 1;
                    }
                }
            }

        }
    }
    return 0;
}


//一个消火栓并且（一个或两个火警）时，联动，20240511修改，老程序存在当消火栓比火警后发生动作，不能联动的问题，把break去掉
uint8 FindTwoFireAndHydrant(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint16 num)
{
    uint16  i;
    uint16 cnt_1 = 0, cnt_2 = 0;
    uint16 hydrant_1 = 0, hydrant_2 = 0;
    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }

    if(fireZone == 0 && twinZone == 0)
        return 0;

    for (i = 0; i < SHARE_LINK_MAX; i++)
    {
        if (fireZone && (System.ShareLinkBuff[i].Stru.FireZone == fireZone))
        {
            if (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE)
            {
                cnt_1++;
            }
            if ((ALARM_ACT == System.ShareLinkBuff[i].Stru.AlarmType) && (TYPE_HYDRANT == System.ShareLinkBuff[i].Stru.SensorType))
            {
                hydrant_1 = 1;
            }
            if ((cnt_1 >= num) && hydrant_1)
            {
                cnt_1 = 1;
                return 1;
            }
        }
        else if (twinZone && (System.ShareLinkBuff[i].Stru.FireZone == twinZone))
        {
            if (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE)
            {
                cnt_2++;
            }
            if ((ALARM_ACT == System.ShareLinkBuff[i].Stru.AlarmType) && (TYPE_HYDRANT == System.ShareLinkBuff[i].Stru.SensorType))
            {
                hydrant_2 = 1;
            }
            if ((cnt_2 >= 2) && hydrant_2)
            {
                return 1;
            }
        }
    }
    return 0;
}

//两个消火栓动作，20240828修改
uint8 FindTwoHydrant(union un_alarm alarm, uint16 fireZone, uint16 twinZone)
{
    uint16  i;
    uint16 hydrant_1 = 0, hydrant_2 = 0;
    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }

    if(fireZone == 0 && twinZone == 0)
        return 0;

    for (i = 0; i < SHARE_LINK_MAX; i++)
    {
        if (fireZone && (System.ShareLinkBuff[i].Stru.FireZone == fireZone))
        {
            if ((ALARM_ACT == System.ShareLinkBuff[i].Stru.AlarmType) && (TYPE_HYDRANT == System.ShareLinkBuff[i].Stru.SensorType))
            {
                hydrant_1 ++;
            }
            if ( hydrant_1 >= 2)
            {
                return 1;
            }
        }
        else if (twinZone && (System.ShareLinkBuff[i].Stru.FireZone == twinZone))
        {
            if ((ALARM_ACT == System.ShareLinkBuff[i].Stru.AlarmType) && (TYPE_HYDRANT == System.ShareLinkBuff[i].Stru.SensorType))
            {
                hydrant_2 ++;
            }
            if (hydrant_2 >= 2)
            {
                return 1;
            }
        }
    }
    return 0;
}


uint8 FindTwoFireOrWindValve(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint8 DeviceType)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 device1 = 0;
    uint16 device2 = 0;

    if((alarm.Stru.DeviceType != DeviceType) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
//	if((alarm.Stru.DeviceType != 250))
//	{
//		return 0;
//	}
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt1++;
            }


//						           if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FEEDBACK
//											 && System.ShareLinkBuff[j].Stru.DeviceType == deviceType)

            else if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FEEDBACK &&
                    System.ShareLinkBuff[j].Stru.DeviceType == DeviceType)
            {
                device1++;
            }
            if((cnt1 >= 2) || device1)
            {
                return 1;
            }
        }
        if(System.ShareLinkBuff[j].Stru.FireZone == twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt2++;
            }
            else if(System.ShareLinkBuff[j].Stru.DeviceType == DeviceType)
            {
                device2++;
            }
            if((cnt2 >= 2) || device2)
            {
                return 1;
            }
        }
    }
    return 0;
}


//相同防火分区联动
uint8 MBusActBySameFireZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
    uint16 j;
    uint8 find = 0;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint8 smoke1 = 0;
    uint8 temp1 = 0;
    uint8 smoke2 = 0;
    uint8 temp2 = 0;
    uint8 hand1 = 0;//20230412
    uint8 hand2 = 0;//20230412

//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((fireZone == 0) && (0 == twinZone))
    {
        return 0;
    }
    if((alarm.Stru.FireZone !=  fireZone) && (alarm.Stru.FireZone !=  twinZone) && (alarm.Stru.FireZone !=  spyZone) && (alarm.Stru.AlarmType != 250)) //不是相同分区
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByFireZone(alarm, ALARM_ACT, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByFireZone(alarm, ALARM_FEEDBACK, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByFireZone(alarm, ALARM_SUPERVISE, fireZone, twinZone);
        break;
    case ALARM_LINK_TWO_FIRE :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone == twinZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt2++;
                    if(cnt2 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SENSOR:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        temp1 = 0;
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp1 == 0)
                    {
                        temp1 = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else
                    {
                        if(System.ShareLinkBuff[j].Stru.SensorType != temp1)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp2 == 0)
                    {
                        temp2 = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else
                    {
                        if(System.ShareLinkBuff[j].Stru.SensorType != temp2)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        temp1 = 1;
                    }
                    else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
                    {
                        smoke1 = 1;
                    }
                    if(smoke1 && temp1)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        temp2 = 1;
                    }
                    else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        smoke2 = 1;
                    }
                    if(smoke2 && temp2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        if((alarm.Stru.AlarmType != ALARM_SUPERVISE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE)
                {
                    cnt2++;
                    if(cnt2 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_TEMP, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_HAND, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, fireZone, twinZone);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, fireZone, twinZone);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, fireZone, twinZone);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT://20220828
        find = FindTwoFireAndHydrant(alarm, fireZone, twinZone, 2);
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrant(alarm, fireZone, twinZone);
        break;



    case LINK_LINK_FIRE_AND_HYDRANT://20231116
        find = FindTwoFireAndHydrant(alarm, fireZone, twinZone, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE://20220828
        find = FindTwoFireOrWindValve(alarm, fireZone, twinZone, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE://20220828
        find = FindTwoFireOrWindValve(alarm, fireZone, twinZone, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        hand1 = 0;
        hand2 = 0;//20230412
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(fireZone && System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand1 = 1;
                    }
                    else
                    {
                        cnt1++;
                        if(cnt1 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                    if(hand1 && cnt1)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(twinZone && System.ShareLinkBuff[j].Stru.FireZone == twinZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand2 = 1;
                    }
                    else
                    {
                        cnt2++;
                        if(cnt2 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                    if(hand2 && cnt2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    default:
        break;
    }
    return find;
}


uint8 FindAnyAlarmByHalfFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                return 1;
            }
        }
    }
    return 0;
}
uint8 FindAnySensorByHalfFireZone(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByHalfFireZone(union un_alarm alarm, uint8 alarmType, uint8 device, uint16 fireZone, uint16 twinZone)
{

    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if (DEVICE_TEMP_VALVE == device)
                {
                    if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        return 1;
                    }
                }
                else
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

//20240511修改，增加对两个火警之间分区是否一致的判断
uint8 FindTwoFireOrWindValveByHalfFireZone(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint8 DeviceType) //20230312
{
    uint16 j;
    uint16 cnt1 = 0;
//	uint16 cnt2 = 0;
    uint16 device1 = 0;
//	uint16 device2 = 0;

    if((alarm.Stru.DeviceType != DeviceType) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(IsSameHalfFireZoneORTwinZone(j, fireZone, twinZone ))
        {
            FindSameZoneOR(j, ALARM_FIRE, DeviceType, &cnt1, &device1);
            if((cnt1 >= 2) || device1)
            {
                return 1;
            }
        }
    }
    return 0;
}

uint8 IsSameHalfFireZoneORTwinZone(uint16 j, uint16 fireZone, uint16 twinZone )
{

    if(fireZone && System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100 )
        return 1;
    if(twinZone && System.ShareLinkBuff[j].Stru.FireZone / 100 ==  twinZone / 100 )
        return 1;
    return 0;
}




//注意，用于手报和消火栓，不能用于模块
//寻找剩余报警信息内相同分区的报警和设备的总数，这个函数要被其他函数调用，与逻辑,报警和设备都要相同分区
void FindSameZoneAND(uint16 j, uint8 alarmType, uint16 sensorType, uint16 * AlarmTotal, uint16 * DeviceTotal)
{
    uint16 cnt1 = 0;
    uint16 i;
    uint16 device1 = 0;
    //20240513新加，保证必须分区要相同
    for(i = j; i < SHARE_LINK_MAX; i++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone)
        {
            if((System.ShareLinkBuff[i].Stru.AlarmType == alarmType))
            {
                cnt1++;
            }
            else if(System.ShareLinkBuff[i].Stru.SensorType ==  sensorType)
            {
                device1++;
            }
        }
    }
    *AlarmTotal = cnt1;
    *DeviceTotal = device1;
    return;
}
//寻找剩余报警信息内相同分区的报警和设备的总数，这个函数要被其他函数调用，或逻辑,报警和设备没必要相同分区
void FindSameZoneOR(uint16 j, uint8 alarmType, uint16 deviceType, uint16 * AlarmTotal, uint16 * DeviceTotal)
{
    uint16 cnt1 = 0;
    uint16 i;
    uint16 device1 = 0;
    //20240513新加，保证必须分区要相同
    for(i = j; i < SHARE_LINK_MAX; i++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone)
        {
            if((System.ShareLinkBuff[i].Stru.AlarmType == alarmType))
            {
                cnt1++;
            }
            if(System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FEEDBACK && System.ShareLinkBuff[i].Stru.DeviceType == deviceType)
            {
                device1++;
            }
        }
    }
    *AlarmTotal = cnt1;
    *DeviceTotal = device1;
    return;
}

//20240511 ，大改，两火一消根据半区联动，要确保输入源之间的防火分区是一致的
uint8 FindTwoFireAndHydrantByHalfFirezone(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint16 num) //20230412
{
    uint16 j;
    uint16 cnt1 = 0;

    uint16 hydrant1 = 0;

    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(IsSameHalfFireZoneORTwinZone(j, fireZone, twinZone))
        {
            FindSameZoneAND(j, ALARM_FIRE, TYPE_HYDRANT, &cnt1, &hydrant1);
            if(hydrant1 && (cnt1 >= num))
            {
                return 1;
            }
        }
        //判断并列分区
    }
    return 0;
}


//20240824 ，在两火一消基础上改，两消根据半区联动，要确保输入源之间的防火分区是一致的
uint8 FindTwoHydrantByHalfFirezone(union un_alarm alarm, uint16 fireZone, uint16 twinZone) //20230412
{
    uint16 j;
    uint16 cnt1 = 0;

    uint16 hydrant1 = 0;

    if((alarm.Stru.SensorType != TYPE_HYDRANT)  && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(IsSameHalfFireZoneORTwinZone(j, fireZone, twinZone))
        {
            FindSameZoneAND(j, ALARM_FIRE, TYPE_HYDRANT, &cnt1, &hydrant1);
            if(hydrant1 >= 2)
            {
                return 1;
            }
        }
        //判断并列分区
    }
    return 0;
}



//半区，任意两火警非手报，要保证两个报警是同一个分区（小的分区）
//20240513有较大改动，主分区和第二分区放在一起，减少循环可能性，简化代码
uint8 FindTwoFireExceptHandByHalfFirezone(union un_alarm alarm, uint16 fireZone, uint16 twinZone) //20230412
{
    uint16 j;
    uint16 cnt1 ;
    uint16 hand1 ;


    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        //先保证探测器半区相同
        if(IsSameHalfFireZoneORTwinZone(j, fireZone, twinZone) 	&& System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
        {
            FindSameZoneAND( j, ALARM_FIRE, TYPE_HAND, &cnt1, &hand1);
            //如果没有手报，探测器必须大于2
            if(hand1 == 0 )
            {
                if( cnt1 >= 2)
                    return 1;
            }
            if(hand1 >= 1)
            {
                if(cnt1 > hand1)
                {
                    return 1;
                }
            }
        }

    }
    return 0;
}

uint8 MBusActByHalfFireZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
    uint16 j, i;
    uint8 find = 0;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint8 smoke1 = 0;
    uint8 temp1 = 0;
    uint8 smoke2 = 0;
    uint8 temp2 = 0;
//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((alarm.Stru.FireZone / 100 !=  fireZone / 100) && (alarm.Stru.FireZone / 100 !=  twinZone / 100) && (alarm.Stru.FireZone / 100 !=  spyZone / 100) && (alarm.Stru.AlarmType != 250)) //不是相同分区
    {
        return 0;
    }
    if(fireZone == 0)
    {
        fireZone = 65530;
    }
    if(twinZone == 0)
    {
        twinZone = 65530;
    }
    if(spyZone == 0)//20231215
    {
        spyZone = 65530;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_ACT, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_FEEDBACK, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_SUPERVISE, fireZone, twinZone);
        break;
    case ALARM_LINK_TWO_FIRE :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                //还必须保证报警设备的小分区是同一个分区，光是半区还不行
                cnt1 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone) && (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE))
                    {
                        cnt1++;
                        if(cnt1 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 == twinZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                cnt2 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone) && (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE))
                    {
                        cnt2++;
                        if(cnt2 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SENSOR:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        temp1 = 0;
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                temp1 = System.ShareLinkBuff[j].Stru.SensorType;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        if(System.ShareLinkBuff[i].Stru.SensorType != temp1)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  twinZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                temp2 = System.ShareLinkBuff[j].Stru.SensorType;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        if(System.ShareLinkBuff[i].Stru.SensorType != temp2)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                temp1 = 0;
                smoke1 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        if(System.ShareLinkBuff[i].Stru.SensorType == TYPE_TEMP)
                        {
                            temp1 = 1;
                        }
                        else if(System.ShareLinkBuff[i].Stru.SensorType == TYPE_SMOKE)//20231123
                        {
                            smoke1 = 1;
                        }
                        if(smoke1 && temp1)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  twinZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
            {
                temp2 = 0;
                smoke2 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        if(System.ShareLinkBuff[i].Stru.SensorType == TYPE_TEMP)
                        {
                            temp2 = 1;
                        }
                        else if(System.ShareLinkBuff[i].Stru.SensorType == TYPE_SMOKE)//20231123
                        {
                            smoke2 = 1;
                        }
                        if(smoke2 && temp2)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
//				if(System.ShareLinkBuff[j].Stru.FireZone/100 ==  twinZone/100)
//                {
//                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//                    {
//						if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
//						{
//							temp2 = 1;
//						}
//						else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
//						{
//							smoke2 = 1;
//						}
//						if(smoke2 && temp2)
//						{
//							find = 1;
//							break;
//						}
//                    }
//                }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        if((alarm.Stru.AlarmType != ALARM_SUPERVISE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  fireZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE))
            {
                cnt1 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_SUPERVISE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        cnt1++;
                        if(cnt1 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
            if((System.ShareLinkBuff[j].Stru.FireZone / 100 ==  twinZone / 100) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE))
            {
                cnt2 = 0;
                for(i = j; i < SHARE_LINK_MAX; i++)
                {
                    if((System.ShareLinkBuff[i].Stru.AlarmType == ALARM_SUPERVISE) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                    {
                        cnt2++;
                        if(cnt2 >= 2)
                        {
                            find = 1;
                            break;
                        }
                    }
                }
            }
//			    if(System.ShareLinkBuff[j].Stru.FireZone/100 ==  twinZone/100)
//                {
//                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE)
//                    {
//						cnt2++;
//						if(cnt2 >= 2)
//						{
//							find = 1;
//							break;
//						}
//                    }
//                }
        }
        break;
    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_TEMP, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_HAND, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, fireZone, twinZone);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, fireZone, twinZone);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByHalfFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, fireZone, twinZone);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, fireZone, twinZone);
        break;

    case LINK_LINK_TWO_FIRE_AND_HYDRANT:        //两火和一消  20230412
        find = FindTwoFireAndHydrantByHalfFirezone(alarm, fireZone, twinZone, 2);
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrantByHalfFirezone(alarm, fireZone, twinZone);
        break;

    case LINK_LINK_FIRE_AND_HYDRANT:        //火和一消  20231116
        find = FindTwoFireAndHydrantByHalfFirezone(alarm, fireZone, twinZone, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, fireZone, twinZone, DEVICE_WIND_VALVE); //20240513
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, fireZone, twinZone, DEVICE_SMOKE_VALVE); //20240513
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND:
        find = FindTwoFireExceptHandByHalfFirezone(alarm, fireZone, twinZone); //20230412
        break;
    default:
        break;
    }
    return find;
}






//uint8 FindTwoFireOrSmokeValveBySpyZone(union un_alarm alarm, uint16 spyZone) //20230531
//{
//    uint16 j;
//    uint16 cnt1 = 0;
////	uint16 cnt2 = 0;
//    uint16 device1 = 0;
////	uint16 device2 = 0;

//    if((alarm.Stru.DeviceType != DEVICE_WIND_VALVE) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    for(j = 0; j < SHARE_LINK_MAX; j++)
//    {
//        if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
//        {
//            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//            {
//                cnt1++;
//            }
//            else if(System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE)
//            {
//                device1++;
//            }
//            if((cnt1 >= 2) || device1)
//            {
//                return 1;
//            }
//        }
//    }
//    return 0;
//}
//20240511修改，增加消火栓先后出现时，有可能不联动的问题
//uint8 FindTwoFireAndHydrantBySpyZone(union un_alarm alarm, uint16 spyZone, uint16 num) //20230531
//{
//    uint16 i;
//    uint16 cnt = 0;
//    uint16 hydrant = 0;
//    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    cnt = 0;
//    for (i = 0; i < SHARE_LINK_MAX; i++)
//    {
//        if (spyZone && (System.ShareLinkBuff[i].Stru.FireZone == spyZone))
//        {
//            if (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE)
//            {
//                cnt++;
//            }
//            if ((ALARM_ACT == System.ShareLinkBuff[i].Stru.AlarmType) && (TYPE_HYDRANT == System.ShareLinkBuff[i].Stru.SensorType))
//            {
//                hydrant = 1;
//            }
//            if ((cnt >= num) && hydrant)
//            {
//                cnt = 1;
//                return 1;
//            }
//        }
//    }

//    return 0;
//}
//uint8 FindTwoFireExceptHandBySpyZone(union un_alarm alarm, uint16 spyZone) //20230531
//{
//    uint16 j;
//    uint16 cnt1 = 0;
////	uint16 cnt2 = 0;
//    uint16 hand1 = 0;
////	uint16 hand2 = 0;

//    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    for(j = 0; j < SHARE_LINK_MAX; j++)
//    {
//        if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
//        {
//            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//            {
//                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
//                {
//                    hand1 = 1;
//                }
//                else
//                {
//                    cnt1++;
//                    if(cnt1 >= 2)
//                    {
//                        return 1;
//                    }
//                }
//                if(cnt1 && hand1)
//                {
//                    return 1;
//                }
//            }
//        }
//    }
//    return 0;
//}


uint8 MBusActBySameSpyZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
    uint16 j;
    uint8 find = 0;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint8 smoke1 = 0;
    uint8 temp1 = 0;
//	uint8 smoke2 = 0;
//	uint8 temp2 = 0;
//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((alarm.Stru.FireZone !=  fireZone) && (alarm.Stru.FireZone !=  twinZone) && (alarm.Stru.FireZone !=  spyZone) && (alarm.Stru.AlarmType != 250)) //不是相同分区
    {
        return 0;
    }
    if(0 == spyZone)
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByFireZone(alarm, ALARM_FIRE, spyZone, 0);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByFireZone(alarm, ALARM_ACT, spyZone, 0);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByFireZone(alarm, ALARM_FEEDBACK, spyZone, 0);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByFireZone(alarm, ALARM_SUPERVISE, spyZone, 0);
        break;
    case ALARM_LINK_TWO_FIRE :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone == spyZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt2++;
                    if(cnt2 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SENSOR:
        temp1 = 0;
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp1 == 0)
                    {
                        temp1 = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else
                    {
                        if(System.ShareLinkBuff[j].Stru.SensorType != temp1)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        temp1 = 1;
                    }
                    else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)//20231123
                    {
                        smoke1 = 1;
                    }
                    if(smoke1 && temp1)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        if((alarm.Stru.AlarmType != ALARM_SUPERVISE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  spyZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, spyZone, 0);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_TEMP, spyZone, 0);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByFireZone(alarm, ALARM_FIRE, TYPE_HAND, spyZone, 0);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, spyZone, 0);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, spyZone, 0);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, spyZone, 0);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, spyZone, 0);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, spyZone, 0);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, spyZone, 0);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, spyZone, 0);
        break;

    case LINK_LINK_TWO_FIRE_AND_HYDRANT:        //两火和一消  20230531
        //借用主逻辑的代码，只要把并列分区改为0就行 20240511更改
//        find = FindTwoFireAndHydrant(alarm, spyZone, 0, 2);
        find = FindTwoHydrant(alarm, spyZone, 0);
        break;


    case LINK_LINK_TWO_HYDRANT:        //两消  20240808
//        find = FindTwoFireAndHydrantBySpyZone(alarm, spyZone, 2);
        //借用主逻辑的代码，只要把并列分区改为0就行 20240511更改
        find = FindTwoFireAndHydrant(alarm, spyZone, 0, 2);

        break;
    case LINK_LINK_FIRE_AND_HYDRANT:        //一火和一消  20230531
//        find = FindTwoFireAndHydrantBySpyZone(alarm, spyZone, 1);
        //借用主逻辑的代码，只要把并列分区改为0就行 20240511更改,只需要一个火警就可以
        find = FindTwoFireAndHydrant(alarm, spyZone, 0, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE:     //两火或一阀
        //借用主分区函数
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, spyZone, 0, DEVICE_WIND_VALVE); //20240513
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE:     //两火或一阀
        //借用主分区函数
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, spyZone, 0, DEVICE_SMOKE_VALVE); //20240513
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND:
//			  find = FindTwoFireExceptHandByHalfFireZone(alarm, spyZone);
        //借用主分区函数

        find = FindTwoFireExceptHandByHalfFirezone(alarm, spyZone, 0);

        break;
    default:
        break;
    }
    return find;
}


//uint8 FindTwoFireOrSmokeValveByHalfSpyZone(union un_alarm alarm, uint16 spyZone) //20230531
//{
//    uint16 j;
//    uint16 cnt1 = 0;
////	uint16 cnt2 = 0;
//    uint16 device1 = 0;
////	uint16 device2 = 0;

//    if((alarm.Stru.DeviceType != DEVICE_WIND_VALVE) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    //20240511增加，0分区时不联动
//    if(spyZone == 0)
//        return 0;
//    for(j = 0; j < SHARE_LINK_MAX; j++)
//    {
//        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
//        {
//            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//            {
//                cnt1++;
//            }
//            else if(System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE)
//            {
//                device1++;
//            }
//            if((cnt1 >= 2) || device1)
//            {
//                return 1;
//            }
//        }
//    }
//    return 0;
//}
// 屏蔽，借用主分区的逻辑
//uint8 FindTwoFireAndHydrantByHalfSpyZone(union un_alarm alarm, uint16 spyZone, uint8 num) //20230531
//{
//    uint16 j;
//    uint16 cnt = 0;
//    uint16 hydrant = 0;
//    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    cnt = 0;
//    for(j = 0; j < SHARE_LINK_MAX; j++)
//    {

//        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
//        {

//            if(System.ShareLinkBuff[j].Stru.AlarmType ==  ALARM_FIRE)
//            {
//                cnt++;
//                if(cnt >= num)
//                {
//                    break;
//                }
//            }
//            else if(System.ShareLinkBuff[j].Stru.SensorType ==  TYPE_HYDRANT)
//            {
//                hydrant = 1;
//            }
//        }
//        if(hydrant && (cnt >= num))
//        {
//            return 1;
//        }
//    }
//    return 0;
//}
//uint8 FindTwoFireExceptHandByHalfSpyZone(union un_alarm alarm, uint16 spyZone) //20230531
//{
//    uint16 i, j;
//    uint16 cnt1 = 0;
////	uint16 cnt2 = 0;
//    uint16 hand1 = 0;
////	uint16 hand2 = 0;

//    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
//    {
//        return 0;
//    }
//    for(j = 0; j < SHARE_LINK_MAX; j++)
//    {
//        hand1 = 0;
//        if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100 && System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//        {

//            cnt1 = 0;
//            //20240506新加，保证独立防火分区一致
//            for(i = j; i < SHARE_LINK_MAX; i++)
//            {
//                if((System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone) && (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE))
//                {
//                    if(System.ShareLinkBuff[i].Stru.SensorType == TYPE_HAND)
//                    {
//                        hand1 = 1;
//                    }
//                    else
//                    {
//                        cnt1++;
//                        if(cnt1 >= 2)
//                        {
//                            return 1;
//                        }
//                    }

//                }
//            }
//            if(cnt1 && hand1)
//            {
//                return 1;
//            }
//        }
//    }
//    return 0;
//}


uint8 MBusActBySameHalfSpyZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
    uint16 j;
    uint8 find = 0;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint8 smoke1 = 0;
    uint8 temp1 = 0;
//	uint8 smoke2 = 0;
//	uint8 temp2 = 0;
//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((alarm.Stru.FireZone / 100 !=  spyZone / 100) && (alarm.Stru.AlarmType != 250)) //不是相同分区
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_FIRE, spyZone, 0);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_ACT, spyZone, 0);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_FEEDBACK, spyZone, 0);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByHalfFireZone(alarm, ALARM_SUPERVISE, spyZone, 0);
        break;
    case ALARM_LINK_TWO_FIRE :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
            if(System.ShareLinkBuff[j].Stru.FireZone / 100 == spyZone / 100)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    cnt2++;
                    if(cnt2 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SENSOR:
        temp1 = 0;
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp1 == 0)
                    {
                        temp1 = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else
                    {
                        if(System.ShareLinkBuff[j].Stru.SensorType != temp1)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        temp1 = 1;
                    }
                    else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)//2023
                    {
                        smoke1 = 1;
                    }
                    if(smoke1 && temp1)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        if((alarm.Stru.AlarmType != ALARM_SUPERVISE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone / 100 ==  spyZone / 100)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_SUPERVISE)
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }
        break;
    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, spyZone, 0);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_TEMP, spyZone, 0);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_FIRE, TYPE_HAND, spyZone, 0);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByHalfFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, spyZone, 0);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, spyZone, 0);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, spyZone, 0);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, spyZone, 0);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, spyZone, 0);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByHalfFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, spyZone, 0);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByHalfFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, spyZone, 0);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT:        //两火和一消  20230531
//        find = FindTwoFireAndHydrantByHalfSpyZone(alarm, spyZone, 2);
        //借用主分区的逻辑
        find = FindTwoFireAndHydrantByHalfFirezone(alarm, spyZone, 0, 2);
        break;
    case LINK_LINK_TWO_HYDRANT:        //两消  20240828
        //借用主分区的逻辑
        find = FindTwoHydrantByHalfFirezone(alarm, spyZone, 0);
        break;

    case LINK_LINK_FIRE_AND_HYDRANT:        //火和一消  20231116
//        find = FindTwoFireAndHydrantByHalfSpyZone(alarm, spyZone, 1);
        //借用主分区的逻辑
        find = FindTwoFireAndHydrantByHalfFirezone(alarm, spyZone, 0, 1);
        break;

    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE:     //两火或一阀
        //借用主分区的逻辑
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, spyZone, 0, DEVICE_WIND_VALVE); //20230412
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE:     //两火或一阀
        //借用主分区的逻辑
        find = FindTwoFireOrWindValveByHalfFireZone(alarm, spyZone, 0, DEVICE_SMOKE_VALVE); //20230412
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND:
        find = 	FindTwoFireExceptHandByHalfFirezone(alarm, spyZone, 0);
//        find = FindTwoFireExceptHandByHalfSpyZone(alarm, spyZone); //20230531
        break;
    default:
        break;
    }
    return find;
}


uint8 FindAnyAlarmByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)//20231122 change
        {
            if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) && fireZone)
            {
                return 1;
            }
            else if((System.ShareLinkBuff[j].Stru.FireZone ==  twinZone) && twinZone)
            {
                return 1;
            }
            else if((System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1)) && fireZone)
            {
                return 1;
            }
            else if((System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1)) && twinZone)
            {
                return 1;
            }
            else if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone) && fireZone)
            {
                return 1;
            }
            else if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone) && twinZone)
            {
                return 1;
            }
        }
    }
    return 0;
}

uint8 FindTwoAlarmByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone) //20231122 change
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    uint16 cntt1 = 0;
    uint16 cntt2 = 0;
    uint16 cntt3 = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt1++;
                if(cnt1 >= 2)
                {
                    return 1;
                }
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt2++;
                if(cnt2 >= 2)
                {
                    return 1;
                }
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt3++;
                if(cnt3 >= 2)
                {
                    return 1;
                }
            }
        }
        if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cntt1++;
                if(cntt1 >= 2)
                {
                    return 1;
                }
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cntt2++;
                if(cntt2 >= 2)
                {
                    return 1;
                }
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cntt3++;
                if(cntt3 >= 2)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
//20230412 add  20231122 change
uint8 FindTwoAlarmExceptHandByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    uint16 hand1 = 0;
    uint16 hand2 = 0;
    uint16 hand3 = 0;

    uint16 cnt4 = 0;//20231122
    uint16 cnt5 = 0;
    uint16 cnt6 = 0;
    uint16 hand4 = 0;
    uint16 hand5 = 0;
    uint16 hand6 = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand1 = 1;
                }
                else
                {
                    cnt1++;
                    if(cnt1 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand1 && cnt1)
                {
                    return 1;
                }
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand2 = 1;
                }
                else
                {
                    cnt2++;
                    if(cnt2 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand2 && cnt2)
                {
                    return 1;
                }
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {

                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand3 = 1;
                }
                else
                {
                    cnt3++;
                    if(cnt3 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand3 && cnt3)
                {
                    return 1;
                }
            }
        }
        if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand4 = 1;
                }
                else
                {
                    cnt4++;
                    if(cnt4 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand4 && cnt4)
                {
                    return 1;
                }
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand5 = 1;
                }
                else
                {
                    cnt5++;
                    if(cnt5 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand5 && cnt5)
                {
                    return 1;
                }
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {

                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand6 = 1;
                }
                else
                {
                    cnt6++;
                    if(cnt6 >= 2)
                    {
                        return 1;
                    }
                }
                if(hand6 && cnt6)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

//20230412 add
uint8 FindTwoFireAndHydrantByCorrelateFireZone(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint8 num)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    uint16 hydrant1 = 0;
    uint16 hydrant2 = 0;
    uint16 hydrant3 = 0;
    uint16 cnt4 = 0;
    uint16 cnt5 = 0;
    uint16 cnt6 = 0;
    uint16 hydrant4 = 0;
    uint16 hydrant5 = 0;
    uint16 hydrant6 = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != ALARM_ACT) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt1++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant1 = 1;
            }
            if((cnt1 >= num) && hydrant1)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt2++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant2 = 1;
            }
            if((cnt2 >= num) && hydrant2)
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone)
        {

            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt3++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant3 = 1;
            }
            if((cnt3 >= num) && hydrant3)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt4++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant4 = 1;
            }
            if((cnt4 >= num) && hydrant4)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt5++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant5 = 1;
            }
            if((cnt5 >= num) && hydrant5)
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone)
        {

            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt6++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant6 = 1;
            }
            if((cnt6 >= num) && hydrant6)
            {
                return 1;
            }
        }
    }
    return 0;
}


//20240828 修改
uint8 FindTwoHydrantByCorrelateFireZone(union un_alarm alarm, uint16 fireZone, uint16 twinZone)
{
    uint16 j;

    uint16 hydrant1 = 0;
    uint16 hydrant2 = 0;
    uint16 hydrant3 = 0;
    uint16 hydrant4 = 0;
    uint16 hydrant5 = 0;
    uint16 hydrant6 = 0;
    if((alarm.Stru.AlarmType != ALARM_ACT) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant1++;
            }
            if(hydrant1 >= 2)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant2 ++;
            }
            if(hydrant2++)
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone)
        {

            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant3 ++;
            }
            if(hydrant3 >= 2)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant4 ++;
            }
            if(hydrant4 >= 2)
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant5 ++;
            }
            if(hydrant5 >= 2)
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone)
        {

            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant6 ++;
            }
            if(hydrant6 >= 2)
            {
                return 1;
            }
        }
    }
    return 0;
}


//20230412 add
uint8 FindTwoFireOrWindValveByCorrelateFireZone(union un_alarm alarm, uint16 fireZone, uint16 twinZone, uint8 DeviceType)

{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    uint16 cnt4 = 0;
    uint16 cnt5 = 0;
    uint16 cnt6 = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != ALARM_ACT) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.FireZone ==  fireZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt1++;
                if(cnt1 >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt2++;
                if(cnt2 >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1 ) ==  fireZone)
        {

            if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
            else if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt3++;
                if(cnt3 >= 2)
                {
                    return 1;
                }
            }
        }
        if(System.ShareLinkBuff[j].Stru.FireZone ==  twinZone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt4++;
                if(cnt4 >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
        }
        else if(System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt5++;
                if(cnt5 >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1 ) ==  twinZone)
        {

            if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
            else if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt6++;
                if(cnt6 >= 2)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnySensorByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint8 sensorType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensorType) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.SensorType == sensorType))
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone + 1) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone + 1))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.SensorType == sensorType))
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1 ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone + 1 ==  twinZone))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.SensorType == sensorType))
            {
                return 1;
            }
        }
    }
    return 0;
}

uint8 FindAnyDeviceByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint8 deviceType, uint16 fireZone, uint16 twinZone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != deviceType) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.DeviceType == deviceType))
            {
                if (DEVICE_TEMP_VALVE == deviceType)
                {
                    if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        return 1;
                    }
                }
                else
                {
                    return 1;
                }
            }

        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone + 1) || (System.ShareLinkBuff[j].Stru.FireZone ==  twinZone + 1))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.DeviceType == deviceType))
            {
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone + 1 ==  fireZone) || (System.ShareLinkBuff[j].Stru.FireZone + 1 ==  twinZone))
        {
            if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.DeviceType == deviceType))
            {
                return 1;
            }
        }
    }
    return 0;
}


uint8 FindTwoSensorByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint8 temp1 = 0;
    uint8 temp2 = 0;
    uint8 temp3 = 0;
    uint8 temp4 = 0;
    uint8 temp5 = 0;
    uint8 temp6 = 0;
//	uint8 temp7= 0;
    uint8 find = 0;
    uint16 j;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp1 == 0)
            {
                temp1 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp1)
                {
                    find = 1;
                    break;
                }

            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  twinZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp2 == 0)
            {
                temp2 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp2)
                {
                    find = 1;
                    break;
                }

            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1)) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp3 == 0)
            {
                temp3 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp3)
                {
                    find = 1;
                    break;
                }

            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1)) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp4 == 0)
            {
                temp4 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp4)
                {
                    find = 1;
                    break;
                }

            }
        }
        else if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp5 == 0)
            {
                temp5 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp5)
                {
                    find = 1;
                    break;
                }

            }
        }
        else if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(temp6 == 0)
            {
                temp6 = System.ShareLinkBuff[j].Stru.SensorType;
            }
            else
            {
                if(System.ShareLinkBuff[j].Stru.SensorType != temp6)
                {
                    find = 1;
                    break;
                }

            }
        }
    }
    return find;
}
uint8 FindSmokeTempByCorrelateFireZone(union un_alarm alarm, uint8 alarmType, uint16 fireZone, uint16 twinZone)
{
    uint8 temp1 = 0;
    uint8 temp2 = 0;
    uint8 temp3 = 0;
    uint8 temp4 = 0;
    uint8 temp5 = 0;
    uint8 temp6 = 0;
    uint8 smoke1 = 0;
    uint8 smoke2 = 0;
    uint8 smoke3 = 0;
    uint8 smoke4 = 0;
    uint8 smoke5 = 0;
    uint8 smoke6 = 0;
//	uint8 find = 0;
    uint16 j;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.FireZone ==  fireZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp1 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke1 = 1;
            }
            if(smoke1 && temp1)
            {
//				find = 1;
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  twinZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp2 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke2 = 1;
            }
            if(smoke2 && temp2)
            {
//				find = 1;
                return 1;
            }
        }
        if((System.ShareLinkBuff[j].Stru.FireZone ==  (fireZone + 1)) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp3 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke3 = 1;
            }
            if(smoke3 && temp3)
            {
//				find = 1;
                return 1;
            }
        }
        else if((System.ShareLinkBuff[j].Stru.FireZone ==  (twinZone + 1)) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp4 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke4 = 1;
            }
            if(smoke4 && temp4)
            {
//				find = 1;
                return 1;
            }
        }

        if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  fireZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp5 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke5 = 1;
            }
            if(smoke5 && temp5)
            {
//				find = 1;
                return 1;
            }
        }
        else if(((System.ShareLinkBuff[j].Stru.FireZone + 1) ==  twinZone) && (System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
            {
                temp6 = 1;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)
            {
                smoke6 = 1;
            }
            if(smoke6 && temp6)
            {
//				find = 1;
                return 1;
            }
        }
    }
    return 0;
}
uint8 MBusActByCorrelateFireZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
//	uint16 j;
    uint8 find = 0;
//	uint8 smoke1 = 0;
//	uint8 temp1 = 0;
//	uint8 smoke2 = 0;
//	uint8 temp2 = 0;
//	uint8 smoke3 = 0;
//	uint8 temp3 = 0;
//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((alarm.Stru.FireZone ==  fireZone) || (alarm.Stru.FireZone ==  twinZone) || (alarm.Stru.AlarmType == 250)) //不是相同分区
    {
        find = 0;
//		return 0;
    }
    else if((alarm.Stru.FireZone ==  fireZone + 1) || (alarm.Stru.FireZone ==  twinZone + 1)) //不是相同分区
    {
        find = 0;
    }
    else if((alarm.Stru.FireZone + 1 ==  fireZone) || (alarm.Stru.FireZone + 1 ==  twinZone)) //不是相同分区
    {
        find = 0;
    }
    else if((alarm.Stru.FireZone ==  spyZone) || (alarm.Stru.FireZone + 1 ==  spyZone) || (alarm.Stru.FireZone ==  spyZone + 1)) //不是相同分区20211201
    {
        find = 0;
    }
    else
    {
        return 0;
    }

    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_ACT, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_FEEDBACK, fireZone, twinZone);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_SUPERVISE, fireZone, twinZone);
        break;
    case ALARM_LINK_TWO_FIRE :
        find = FindTwoAlarmByCorrelateFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    case ALARM_LINK_TWO_SENSOR:
        find = FindTwoSensorByCorrelateFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    case ALARM_LINK_SMOKE_TEMP:
        find = FindSmokeTempByCorrelateFireZone(alarm, ALARM_FIRE, fireZone, twinZone); //20231122
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        find = FindTwoAlarmByCorrelateFireZone(alarm, ALARM_SUPERVISE, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_TEMP, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_HAND, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, fireZone, twinZone);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, fireZone, twinZone);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, fireZone, twinZone);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, fireZone, twinZone);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, fireZone, twinZone);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT://20230412
        find = FindTwoFireAndHydrantByCorrelateFireZone(alarm, fireZone, twinZone, 2); //20231122 change
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrantByCorrelateFireZone(alarm, fireZone, twinZone); //20231122 change
        break;

    case LINK_LINK_FIRE_AND_HYDRANT://20231116
        find = FindTwoFireAndHydrantByCorrelateFireZone(alarm, fireZone, twinZone, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE://20230412
        find = FindTwoFireOrWindValveByCorrelateFireZone(alarm, fireZone, twinZone, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE://20230412
        find = FindTwoFireOrWindValveByCorrelateFireZone(alarm, fireZone, twinZone, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find = FindTwoAlarmExceptHandByCorrelateFireZone(alarm, ALARM_FIRE, fireZone, twinZone);
        break;
    default:
        break;
    }
    return find;
}

uint8 MBusActByCorrelateSpyZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint16 fireZone, uint16 twinZone, uint16 spyZone)
{
//	uint16 j;
    uint8 find = 0;
//	uint16 cnt = 0;
//	uint8 smoke1 = 0;
//	uint8 temp1 = 0;
//	uint8 smoke2 = 0;
//	uint8 temp2 = 0;
//	uint8 smoke3 = 0;
//	uint8 temp3 = 0;
//	fireZone = 	SensorAttribute[channel][addr].FireZone;
//	twinZone = SensorAttribute[channel][addr].TwinZone;
    if((0 == spyZone))
    {
        return 0;
    }
    if((alarm.Stru.FireZone ==  fireZone || alarm.Stru.FireZone ==  twinZone) || (alarm.Stru.AlarmType == 250)) //不是相同分区
    {
        find = 0;
    }
    else if((alarm.Stru.FireZone ==  fireZone + 1) || (alarm.Stru.FireZone ==  twinZone + 1)) //不是相同分区
    {
        find = 0;
    }
    else if((alarm.Stru.FireZone + 1 ==  fireZone) || (alarm.Stru.FireZone + 1 ==  twinZone)) //不是相同分区
    {
        find = 0;
    }
    else if((alarm.Stru.FireZone ==  spyZone) && (alarm.Stru.FireZone + 1 ==  spyZone) && (alarm.Stru.FireZone ==  spyZone + 1)) //不是相同分区20211201
    {
        find = 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_FIRE, spyZone, 65530);
        break;
    case ALARM_LINK_ANY_ACT:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_ACT, spyZone, 65530);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_FEEDBACK, spyZone, 65530);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find = FindAnyAlarmByCorrelateFireZone(alarm, ALARM_SUPERVISE, spyZone, 65530);
        break;
    case ALARM_LINK_TWO_FIRE :
        find = FindTwoAlarmByCorrelateFireZone(alarm, ALARM_FIRE, spyZone, 65530);
        break;
    case ALARM_LINK_TWO_SENSOR:
        find = FindTwoSensorByCorrelateFireZone(alarm, ALARM_FIRE, spyZone, 65530); //20231122
        break;
    case ALARM_LINK_SMOKE_TEMP:
        find = FindSmokeTempByCorrelateFireZone(alarm, ALARM_FIRE, spyZone, 65530); //20231122
        break;
    case ALARM_LINK_TWO_SUPERVISE:
        find = FindTwoAlarmByCorrelateFireZone(alarm, ALARM_SUPERVISE, spyZone, 65530);
        break;
    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_SMOKE, spyZone, 65530);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_TEMP, spyZone, 65530);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_FIRE, TYPE_HAND, spyZone, 65530);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_ACT, TYPE_HYDRANT, spyZone, 65530);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, spyZone, 65530);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, spyZone, 65530);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, spyZone, 65530);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, spyZone, 65530);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByCorrelateFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP, spyZone, 65530);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByCorrelateFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, spyZone, 65530);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT://20230531
        find = FindTwoFireAndHydrantByCorrelateFireZone(alarm, spyZone, 65530, 2);
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrantByCorrelateFireZone(alarm, spyZone, 65530);
        break;
    case LINK_LINK_FIRE_AND_HYDRANT://20231116
        find = FindTwoFireAndHydrantByCorrelateFireZone(alarm, spyZone, 65530, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE://20230531
        find = FindTwoFireOrWindValveByCorrelateFireZone(alarm, spyZone, 65530, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE://20230531
        find = FindTwoFireOrWindValveByCorrelateFireZone(alarm, spyZone, 65530, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230531
        find = FindTwoAlarmExceptHandByCorrelateFireZone(alarm, ALARM_FIRE, spyZone, 65530);
        break;
    default:
        break;
    }
    return find;
}
//20230206
uint8 FindAnyAlarmByAnyFireZone(union un_alarm alarm, uint8 alarmType, uint8 num)
{
    uint16 i, j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(i = 0; i < SHARE_LINK_MAX; i++)
    {
        if(System.ShareLinkBuff[i].Stru.AlarmType == alarmType)
        {
            cnt = 0;
            for(j = i; j < SHARE_LINK_MAX; j++)
            {
                if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                {
                    cnt++;
                    if(cnt >= num)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
//20230412 add
uint8 FindAnyAlarmExceptHandByAnyFireZone(union un_alarm alarm, uint8 alarmType, uint8 num)
{
    uint16 i, j;
    uint16 cnt = 0;
    uint16 hand1 = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(i = 0; i < SHARE_LINK_MAX; i++)
    {
        if(System.ShareLinkBuff[i].Stru.AlarmType == alarmType)
        {
            cnt = 0;
            hand1 = 0;
            for(j = i; j < SHARE_LINK_MAX; j++)
            {
                if((System.ShareLinkBuff[j].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[j].Stru.FireZone == System.ShareLinkBuff[i].Stru.FireZone))
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand1 = 1;
                    }
                    else
                    {
                        cnt++;
                        if(cnt >= num)
                        {
                            return 1;
                        }
                    }
                    if(hand1 && cnt)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
uint8 FindAnySensorByAnyFireZone(union un_alarm alarm, uint8 alarmType, uint8 sensor)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
            {
                return 1;
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByAnyFireZone(union un_alarm alarm, uint8 alarmType, uint8 device)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }


    for(j = 0; j < SHARE_LINK_MAX; j++)
    {

        //20240603修改
        if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
        {
            if(System.ShareLinkBuff[j].Stru.DeviceType == device)
            {
                if (DEVICE_TEMP_VALVE == device)
                {
                    if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        return 1;
                    }
                }
                else
                {
                    return 1;
                }
            }
        }


//
//        if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
//        {
//            if(System.ShareLinkBuff[j].Stru.DeviceType == device)
//            {
//                return 1;
//            }
//        }
    }
    return 0;
}
uint8 FindTwoSensorByAnyFireZone(union un_alarm alarm, uint8 alarmType, uint8 sensor)
{
    uint16 j, k;
    uint8 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
            {
                cnt = 0;
                for(k = j; k < SHARE_LINK_MAX; k++)
                {
                    if((System.ShareLinkBuff[k].Stru.AlarmType == alarmType) && (System.ShareLinkBuff[k].Stru.SensorType == sensor))
                    {
                        if(System.ShareLinkBuff[k].Stru.FireZone == System.ShareLinkBuff[j].Stru.FireZone)
                        {
                            cnt ++;
                            if(cnt >= 2)
                            {
                                return 1;
                            }
                        }

                    }
                }
            }
        }
    }
    return 0;
}



uint8 FindTwoFireAndHydrantByAnyFirezone(union un_alarm alarm, uint8 num)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 hydrant1 = 0;
    if((alarm.Stru.SensorType != TYPE_HYDRANT) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }

    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.AlarmType ==  ALARM_FIRE  || System.ShareLinkBuff[j].Stru.SensorType ==  TYPE_HYDRANT)
        {
            FindSameZoneAND(j, ALARM_FIRE, TYPE_HYDRANT, &cnt1, &hydrant1);
            if(hydrant1 && (cnt1 >= num))
            {
                return 1;
            }

        }
    }
    return 0;
}




//20240828
uint8 FindTwoHydrantByAnyFirezone(union un_alarm alarm)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 hydrant1 = 0;
    if((alarm.Stru.SensorType != TYPE_HYDRANT)  && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }

    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SensorType ==  TYPE_HYDRANT)
        {
            FindSameZoneAND(j, ALARM_FIRE, TYPE_HYDRANT, &cnt1, &hydrant1);
            if(hydrant1 >= 2)
            {
                return 1;
            }

        }
    }
    return 0;
}



uint8 FindTwoFireOrWindValveByAnyFireZone(union un_alarm alarm, uint8 DeviceType)
{
    uint16 i, j;
    uint16 cnt1 = 0;
//	uint16 cnt2 = 0;
    uint16 device1 = 0;
//	uint16 device2 = 0;

    if((alarm.Stru.DeviceType != DEVICE_WIND_VALVE) && (alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
//	if((alarm.Stru.DeviceType != 250))
//	{
//		return 0;
//	}
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
        {
            for(i = j; i < SHARE_LINK_MAX; i++)
            {
                if((System.ShareLinkBuff[j].Stru.FireZone ==  System.ShareLinkBuff[i].Stru.FireZone) && (System.ShareLinkBuff[i].Stru.AlarmType == ALARM_FIRE))
                {
                    cnt1++;
                }
            }
        }
        else if(System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE)
        {
            device1++;
        }
        if((cnt1 >= 2) || device1)
        {
            return 1;
        }
    }

    return 0;
}

//uint8 MBusActBySameFloor(union un_alarm alarm,uint8 channel,uint8 addr,uint8 actLog,uint8 building,uint8 unit,uint8 floor)
//{
//	uint16 j;
//	uint8 find = 0;
////	uint16 cnt = 0;
//	uint8 temp = 0;
//	uint8 smoke = 0;
//	if((alarm.Stru.Floor !=  floor)&& (alarm.Stru.AlarmType != 250))
//    {
//		return 0;
//    }
//    switch(actLog)
//    {
//        case ALARM_LINK_ANY_FIRE:
//			find =  FindAnyAlarmByFloor(alarm,ALARM_FIRE,1,building,unit,floor);
//			break;
//		case ALARM_LINK_ANY_ACT:
//			find =  FindAnyAlarmByFloor(alarm,ALARM_ACT,1,building,unit,floor);
//			break;
//		case ALARM_LINK_ANY_FEEDBACK:
//			find =  FindAnyAlarmByFloor(alarm,ALARM_FEEDBACK,1,building,unit,floor);
//			break;
//		case ALARM_LINK_ANY_SUPERVISE:
//			find =  FindAnyAlarmByFloor(alarm,ALARM_SUPERVISE,1,building,unit,floor);
//			break;
//		case ALARM_LINK_TWO_FIRE :
//			find =  FindAnyAlarmByFloor(alarm,ALARM_FIRE,2,building,unit,floor);
//			break;
//		case ALARM_LINK_TWO_SENSOR  :
//			if((alarm.Stru.AlarmType != ALARM_FIRE) &&(alarm.Stru.AlarmType != 250))
//			{
//				return 0;
//			}
//			for(j = 0;j < SHARE_LINK_MAX;j++)
//			{
//				if((System.ShareLinkBuff[j].Stru.Floor ==  floor)&&(System.ShareLinkBuff[j].Stru.Building ==  building)&& (System.ShareLinkBuff[j].Stru.Unit == unit))
//				{
//					if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//					{
//						if(temp == 0)
//						{
//							temp = System.ShareLinkBuff[j].Stru.SensorType;
//						}
//						else if(temp != System.ShareLinkBuff[j].Stru.SensorType)
//						{
//							return 1;
//						}
//					}
//				}
//			}
//			break;
//		case ALARM_LINK_SMOKE_TEMP  :
//			if((alarm.Stru.AlarmType != ALARM_FIRE) &&(alarm.Stru.AlarmType != 250))
//			{
//				return 0;
//			}
//			for(j = 0;j < SHARE_LINK_MAX;j++)
//			{
//				if((System.ShareLinkBuff[j].Stru.Floor ==  floor)&&(System.ShareLinkBuff[j].Stru.Building ==  building)&& (System.ShareLinkBuff[j].Stru.Unit == unit))
//				{
//					if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
//					{
//						if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
//						{
//							smoke = 1;
//						}
//						else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
//						{
//							temp = 1;
//						}
//						if(smoke&&temp)
//						{
//							return 1;
//						}
//					}
//				}
//			}
//			break;
//		case ALARM_LINK_TWO_SUPERVISE  :
//			find =  FindAnyAlarmByFloor(alarm,ALARM_SUPERVISE,2,building,unit,floor);
//			break;

//		case TYPE_LINK_ANY_SMOKE:
//			find = FindAnySensorByFloor(alarm,ALARM_FIRE,TYPE_SMOKE,building,unit,floor);
//			break;
//		case TYPE_LINK_ANY_TEMP:
//			find = FindAnySensorByFloor(alarm,ALARM_FIRE,TYPE_TEMP,building,unit,floor);
//			break;
//		case TYPE_LINK_ANY_HAND:
//			find = FindAnySensorByFloor(alarm,ALARM_FIRE,TYPE_HAND,building,unit,floor);
//			break;
//		case TYPE_LINK_ANY_HYDRANT:
//			find = FindAnySensorByFloor(alarm,ALARM_ACT,TYPE_HYDRANT,building,unit,floor);
//			break;
//		case TYPE_LINK_ANY_CURRENT:
//			find = FindAnyDeviceByFloor(alarm,ALARM_SUPERVISE,DEVICE_CURRENT,building,unit,floor);
//			break;             // 水流指示
//		case TYPE_LINK_ANY_PRESS :
//			find = FindAnyDeviceByFloor(alarm,ALARM_SUPERVISE,DEVICE_PRESS,building,unit,floor);
//			break;              // 压力开关
//		case LINK_LINK_ANY_SMOKE_VALVE:
//			find = FindAnyDeviceByFloor(alarm,ALARM_ACT,DEVICE_SMOKE_VALVE,building,unit,floor);
//			break;
//		case LINK_LINK_ANY_WIND_VALVE:
//			find = FindAnyDeviceByFloor(alarm,ALARM_ACT,DEVICE_WIND_VALVE,building,unit,floor);
//			break;
//		case LINK_LINK_ANY_GAS:     //气体启停
//			find = FindAnySensorByFloor(alarm,ALARM_ACT,TYPE_ACT_STOP,building,unit,floor);
//			break;
//		case LINK_LINK_TEMP_VALVE:  //防火阀
//			find = FindAnyDeviceByFloor(alarm,ALARM_ACT,DEVICE_TEMP_VALVE,building,unit,floor);
//			break;
//        default:
//            break;
//	}
//    return find;
//
//}
uint8 MBusActByAnyFireZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog) //20230205 add
{
    uint16 j, k;
    uint8 find = 0;
//	uint16 cnt = 0;
    uint8 temp = 0;
    uint8 smoke = 0;
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_FIRE, 1);
        break;
    case ALARM_LINK_ANY_ACT:
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_ACT, 1);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_FEEDBACK, 1);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_SUPERVISE, 1);
        break;
    case ALARM_LINK_TWO_FIRE :
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_FIRE, 2);
        break;
    case ALARM_LINK_TWO_SENSOR  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {

            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                temp = 0;
                for(k = j; k < SHARE_LINK_MAX; k++)
                {
                    if(System.ShareLinkBuff[k].Stru.FireZone ==  System.ShareLinkBuff[j].Stru.FireZone)
                    {
                        if(temp == 0)
                        {
                            temp = System.ShareLinkBuff[j].Stru.SensorType;
                        }
                        else if(temp != System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                temp = 0;
                for(k = j; k < SHARE_LINK_MAX; k++)
                {
                    if(System.ShareLinkBuff[k].Stru.FireZone ==  System.ShareLinkBuff[j].Stru.FireZone)
                    {
                        if(TYPE_SMOKE == System.ShareLinkBuff[k].Stru.SensorType)
                        {
                            smoke = 1;
                        }
                        else if(TYPE_TEMP == System.ShareLinkBuff[k].Stru.SensorType)
                        {
                            temp = 1;
                        }
                        if(smoke && temp)
                        {
                            return 1;
                        }
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE  :
        find =  FindAnyAlarmByAnyFireZone(alarm, ALARM_SUPERVISE, 2);
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByAnyFireZone(alarm, ALARM_FIRE, TYPE_SMOKE);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByAnyFireZone(alarm, ALARM_FIRE, TYPE_TEMP);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByAnyFireZone(alarm, ALARM_FIRE, TYPE_HAND);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByAnyFireZone(alarm, ALARM_ACT, TYPE_HYDRANT);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByAnyFireZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByAnyFireZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByAnyFireZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByAnyFireZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByAnyFireZone(alarm, ALARM_ACT, TYPE_ACT_STOP);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByAnyFireZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE);
        break;

    case LINK_LINK_TWO_FIRE_AND_HYDRANT:        //两火和一消  20230412
        find = FindTwoFireAndHydrantByAnyFirezone(alarm, 2);
        break;
    case LINK_LINK_TWO_HYDRANT:        //两消  20240828
        find = FindTwoHydrantByAnyFirezone(alarm);
        break;
    case LINK_LINK_FIRE_AND_HYDRANT:        //火和一消  20231116
        find = FindTwoFireAndHydrantByAnyFirezone(alarm, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByAnyFireZone(alarm, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByAnyFireZone(alarm, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find = FindAnyAlarmExceptHandByAnyFireZone(alarm, ALARM_FIRE, 2);
    default:
        break;
    }
    return find;

}
uint8 FindAnyAlarmByCorrelateFloor(union un_alarm alarm, uint8 alarmType, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Building ==  building) && (System.ShareLinkBuff[j].Stru.Unit == unit))
        {
            if((System.ShareLinkBuff[j].Stru.Floor ==  floor) || (System.ShareLinkBuff[j].Stru.Floor ==  floor + 1) || (System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor))
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindTwoAlarmByCorrelateFloor(union un_alarm alarm, uint8 alarmType, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Building ==  building) && (System.ShareLinkBuff[j].Stru.Unit == unit))
        {
            if(System.ShareLinkBuff[j].Stru.Floor ==  floor)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(++cnt1 >= 2)
                    {
                        return 1;
                    }

                }
            }
            else if(System.ShareLinkBuff[j].Stru.Floor ==  floor + 1)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(++cnt2 >= 2)
                    {
                        return 1;
                    }

                }
            }
            else if(System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(++cnt3 >= 2)
                    {
                        return 1;
                    }

                }
            }
        }
    }
    return 0;
}

//20230412
uint8 FindTwoAlarmExceptHandByCorrelateFloor(union un_alarm alarm, uint8 alarmType, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    uint16 cnt1 = 0;
    uint16 cnt2 = 0;
    uint16 cnt3 = 0;
    uint16 hand1 = 0;
    uint16 hand2 = 0;
    uint16 hand3 = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Building ==  building) && (System.ShareLinkBuff[j].Stru.Unit == unit))
        {
            if(System.ShareLinkBuff[j].Stru.Floor ==  floor)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand1 = 1;
                    }
                    else
                    {
                        if(++cnt1 >= 2)
                        {
                            return 1;
                        }
                    }
                    if(hand1 && cnt1)
                    {
                        return 1;
                    }

                }
            }
            else if(System.ShareLinkBuff[j].Stru.Floor ==  floor + 1)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand2 = 1;
                    }
                    else
                    {
                        if(++cnt2 >= 2)
                        {
                            return 1;
                        }
                    }
                    if(hand2 && cnt2)
                    {
                        return 1;
                    }

                }
            }
            else if(System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                    {
                        hand3 = 1;
                    }
                    else
                    {
                        if(++cnt3 >= 2)
                        {
                            return 1;
                        }
                    }
                    if(hand3 && cnt3)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
uint8 FindAnySensorByCorrelateFloor(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Building ==  building) && (System.ShareLinkBuff[j].Stru.Unit == unit))
        {
            if((System.ShareLinkBuff[j].Stru.Floor ==  floor) || (System.ShareLinkBuff[j].Stru.Floor ==  floor + 1) || (System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor))
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByCorrelateFloor(union un_alarm alarm, uint8 alarmType, uint8 device, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Building ==  building) && (System.ShareLinkBuff[j].Stru.Unit == unit))
        {
            if((System.ShareLinkBuff[j].Stru.Floor ==  floor) || (System.ShareLinkBuff[j].Stru.Floor ==  floor + 1) || (System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor))
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
                {
                    if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                    {
                        if (DEVICE_TEMP_VALVE == device)
                        {
                            if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                            {
                                return 1;
                            }
                        }
                        else
                        {
                            return 1;
                        }

                    }
                }
            }
        }
    }
    return 0;
}
uint8 MBusActByCorrelateFloor(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint8 building, uint8 unit, uint8 floor)
{
    uint16 j;
    uint8 find = 0;
//	uint16 cnt = 0;
    uint8 temp1 = 0;
    uint8 smoke1 = 0;
    uint8 temp2 = 0;
    uint8 smoke2 = 0;
    uint8 temp3 = 0;
    uint8 smoke3 = 0;
    if((alarm.Stru.Floor !=  floor) && (alarm.Stru.Floor !=  floor + 1) && (alarm.Stru.Floor + 1 != floor) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find =  FindAnyAlarmByCorrelateFloor(alarm, ALARM_FIRE, building, unit, floor);
        break;
    case ALARM_LINK_ANY_ACT:
        find =  FindAnyAlarmByCorrelateFloor(alarm, ALARM_ACT, building, unit, floor);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find =  FindAnyAlarmByCorrelateFloor(alarm, ALARM_FEEDBACK, building, unit, floor);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find =  FindAnyAlarmByCorrelateFloor(alarm, ALARM_SUPERVISE, building, unit, floor);
        break;
    case ALARM_LINK_TWO_FIRE :
        find =  FindTwoAlarmByCorrelateFloor(alarm, ALARM_FIRE, building, unit, floor);
        break;
    case ALARM_LINK_TWO_SENSOR  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building ==  building))
            {
                if(System.ShareLinkBuff[j].Stru.Floor ==  floor)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(temp1 == 0)
                        {
                            temp1 = System.ShareLinkBuff[j].Stru.SensorType;
                        }
                        else if(temp1 != System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                }
                else if(System.ShareLinkBuff[j].Stru.Floor ==  floor + 1)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(temp2 == 0)
                        {
                            temp2 = System.ShareLinkBuff[j].Stru.SensorType;
                        }
                        else if(temp2 != System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                }
                else if(System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(temp3 == 0)
                        {
                            temp3 = System.ShareLinkBuff[j].Stru.SensorType;
                        }
                        else if(temp3 != System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building ==  building))
            {
                if(System.ShareLinkBuff[j].Stru.Floor ==  floor)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            smoke1 = 1;
                        }
                        else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            temp1 = 1;
                        }
                        if(smoke1 && temp1)
                        {
                            return 1;
                        }
                    }
                }
                else if(System.ShareLinkBuff[j].Stru.Floor ==  floor + 1)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            smoke2 = 1;
                        }
                        else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            temp2 = 1;
                        }
                        if(smoke2 && temp2)
                        {
                            return 1;
                        }
                    }
                }
                else if(System.ShareLinkBuff[j].Stru.Floor + 1 ==  floor)
                {
                    if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                    {
                        if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            smoke3 = 1;
                        }
                        else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            temp3 = 1;
                        }
                        if(smoke3 && temp3)
                        {
                            return 1;
                        }
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE  :
        find =  FindTwoAlarmByCorrelateFloor(alarm, ALARM_SUPERVISE, building, unit, floor);
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByCorrelateFloor(alarm, ALARM_FIRE, TYPE_SMOKE, building, unit, floor);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByCorrelateFloor(alarm, ALARM_FIRE, TYPE_TEMP, building, unit, floor);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByCorrelateFloor(alarm, ALARM_FIRE, TYPE_HAND, building, unit, floor);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByCorrelateFloor(alarm, ALARM_ACT, TYPE_HYDRANT, building, unit, floor);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByCorrelateFloor(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, building, unit, floor);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByCorrelateFloor(alarm, ALARM_SUPERVISE, DEVICE_PRESS, building, unit, floor);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByCorrelateFloor(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, building, unit, floor);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByCorrelateFloor(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, building, unit, floor);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByCorrelateFloor(alarm, ALARM_ACT, TYPE_ACT_STOP, building, unit, floor);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByCorrelateFloor(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, building, unit, floor);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find = FindTwoAlarmExceptHandByCorrelateFloor(alarm, ALARM_FIRE, building, unit, floor);
        break;
    default:
        break;
    }
    return find;

}
uint8 FindAnyAlarmByUnit(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building, uint8 unit)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt++;
                if(cnt >= num)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
//20230412
uint8 FindAnyAlarmExceptHandByUnit(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building, uint8 unit)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hand = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand = 1;
                }
                else
                {
                    cnt++;
                    if(cnt >= num)
                    {
                        return 1;
                    }
                }
                if(hand && cnt)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}


//20230412
uint8 FindTwoFireAndHydrantByUnit(union un_alarm alarm, uint8 building, uint8 unit, uint8 num)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant = 1;
            }
            if(hydrant && (cnt >= num))
            {
                return 1;
            }
        }
    }
    return 0;
}




//20240828
uint8 FindTwoHydrantByUnit(union un_alarm alarm, uint8 building, uint8 unit)
{
    uint16 j;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant ++;
            }
            if(hydrant >= 2)
            {
                return 1;
            }
        }
    }
    return 0;
}




//20230412
uint8 FindTwoFireOrWindValveByUnit(union un_alarm alarm, uint8 building, uint8 unit, uint8 DeviceType)

{
    uint16 j;
    uint16 cnt = 0;
//	uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
                if(cnt >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }
        }
    }
    return 0;
}


uint8 FindAnySensorByUnit(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint8 building, uint8 unit)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByUnit(union un_alarm alarm, uint8 alarmType, uint8 device, uint8 building, uint8 unit)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Building == building))
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                {
                    if (DEVICE_TEMP_VALVE == device)
                    {
                        if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                    else
                    {
                        return 1;
                    }

                }
            }
        }
    }
    return 0;
}
uint8 MBusActBySameUint(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint8 building, uint8 unit)
{

    uint16 j;
    uint8 find = 0;
//	uint16 cnt = 0;
    uint8 temp = 0;
    uint8 smoke = 0;
    if((alarm.Stru.Unit !=  unit) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if(unit == 0)
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find =  FindAnyAlarmByUnit(alarm, ALARM_FIRE, 1, building, unit);
        break;
    case ALARM_LINK_ANY_ACT:
        find =  FindAnyAlarmByUnit(alarm, ALARM_ACT, 1, building, unit);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find =  FindAnyAlarmByUnit(alarm, ALARM_FEEDBACK, 1, building, unit);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find =  FindAnyAlarmByUnit(alarm, ALARM_SUPERVISE, 1, building, unit);
        break;
    case ALARM_LINK_TWO_FIRE :
        find =  FindAnyAlarmByUnit(alarm, ALARM_FIRE, 2, building, unit);
        break;
    case ALARM_LINK_TWO_SENSOR  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Unit ==  building))
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp == 0)
                    {
                        temp = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else if(temp != System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        return 1;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if((System.ShareLinkBuff[j].Stru.Unit ==  unit) && (System.ShareLinkBuff[j].Stru.Unit ==  building))
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        smoke = 1;
                    }
                    else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        temp = 1;
                    }
                    if(smoke && temp)
                    {
                        return 1;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE  :
        find =  FindAnyAlarmByUnit(alarm, ALARM_SUPERVISE, 2, building, unit);
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByUnit(alarm, ALARM_FIRE, TYPE_SMOKE, building, unit);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByUnit(alarm, ALARM_FIRE, TYPE_TEMP, building, unit);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByUnit(alarm, ALARM_FIRE, TYPE_HAND, building, unit);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByUnit(alarm, ALARM_ACT, TYPE_HYDRANT, building, unit);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByUnit(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, building, unit);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByUnit(alarm, ALARM_SUPERVISE, DEVICE_PRESS, building, unit);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByUnit(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, building, unit);
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByUnit(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, building, unit);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByUnit(alarm, ALARM_ACT, TYPE_ACT_STOP, building, unit);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByUnit(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, building, unit);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT://20230412
        find = FindTwoFireAndHydrantByUnit(alarm, building, unit, 2);
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrantByUnit(alarm, building, unit);
        break;
    case LINK_LINK_FIRE_AND_HYDRANT://20231116
        find = FindTwoFireAndHydrantByUnit(alarm, building, unit, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE://20230412
        find = FindTwoFireOrWindValveByUnit(alarm, building, unit, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE://20230412
        find = FindTwoFireOrWindValveByUnit(alarm, building, unit, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find = FindAnyAlarmExceptHandByUnit(alarm, ALARM_FIRE, 2, building, unit);
        break;
    default:
        break;
    }
    return find;

}
uint8 FindAnyAlarmByBuilding(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt++;
                if(cnt >= num)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyAlarmExceptHandByBuilding(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hand = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand = 1;
                }
                else
                {
                    cnt++;
                    if(cnt >= num)
                    {
                        return 1;
                    }
                }
                if(hand && cnt)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
//20230412
uint8 FindTwoFireAndHydrantByBuilding(union un_alarm alarm, uint8 building, uint8 num)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant = 1;
            }
            if(hydrant && (cnt >= num))
            {
                return 1;
            }
        }
    }
    return 0;
}
//240828
uint8 FindTwoHydrantByBuilding(union un_alarm alarm, uint8 building)
{
    uint16 j;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant ++;
            }
            if(hydrant >= 2)
            {
                return 1;
            }
        }
    }
    return 0;
}
//20230412
uint8 FindTwoFireOrWindValveByBuilding(union un_alarm alarm, uint8 building, uint8 DeviceType)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
                if(cnt >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType))
            {
                return 1;
            }
        }
    }
    return 0;
}


uint8 FindAnySensorByBuilding(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint8 building)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByBuilding(union un_alarm alarm, uint8 alarmType, uint8 device, uint8 building)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                {
                    if (DEVICE_TEMP_VALVE == device)
                    {
                        if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                    else
                    {
                        return 1;
                    }

                }
            }
        }
    }
    return 0;
}


uint8 FindAnyAlarmByBuliding(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt++;
                if(cnt >= num)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}


uint8 FindAnySensorByBuliding(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint8 building)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

uint8 FindAnyAlarmBySmokeZone(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 smokezone)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                cnt++;
                if(cnt >= num)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceByBuliding(union un_alarm alarm, uint8 alarmType, uint8 device, uint8 building)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                {
                    if (DEVICE_TEMP_VALVE == device)
                    {
                        if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                    else
                    {
                        return 1;
                    }

                }
            }
        }
    }
    return 0;
}


uint8 FindAnyAlarmExceptHandByBuliding(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 building)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hand = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.Building ==  building)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand = 1;
                }
                else
                {
                    cnt++;
                    if(cnt >= num)
                    {
                        return 1;
                    }
                }
                if(hand && cnt)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8  MBusActBySameBuilding(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint8 building)
{
    uint16 j;
    uint8 find = 0;
//	uint16 cnt = 0;
    uint8 temp = 0;
    uint8 smoke = 0;
    if((alarm.Stru.Building !=  building) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if(building == 0)
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find =  FindAnyAlarmByBuliding(alarm, ALARM_FIRE, 1, building);
        break;
    case ALARM_LINK_ANY_ACT:
        find =  FindAnyAlarmByBuliding(alarm, ALARM_ACT, 1, building);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find =  FindAnyAlarmByBuliding(alarm, ALARM_FEEDBACK, 1, building);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find =  FindAnyAlarmByBuliding(alarm, ALARM_SUPERVISE, 1, building);
        break;
    case ALARM_LINK_TWO_FIRE :
        find =  FindAnyAlarmByBuliding(alarm, ALARM_FIRE, 2, building);
        break;
    case ALARM_LINK_TWO_SENSOR  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.Building ==  building)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp == 0)
                    {
                        temp = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else if(temp != System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        return 1;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP  :
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.Building ==  building)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(TYPE_SMOKE == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        smoke = 1;
                    }
                    else if(TYPE_TEMP == System.ShareLinkBuff[j].Stru.SensorType)
                    {
                        temp = 1;
                    }
                    if(smoke && temp)
                    {
                        return 1;
                    }
                }
            }
        }
        break;
    case ALARM_LINK_TWO_SUPERVISE  :
        find =  FindAnyAlarmByBuliding(alarm, ALARM_SUPERVISE, 2, building);
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorByBuliding(alarm, ALARM_FIRE, TYPE_SMOKE, building);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorByBuliding(alarm, ALARM_FIRE, TYPE_TEMP, building);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorByBuliding(alarm, ALARM_FIRE, TYPE_HAND, building);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorByBuliding(alarm, ALARM_ACT, TYPE_HYDRANT, building);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnyDeviceByBuliding(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, building);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceByBuliding(alarm, ALARM_SUPERVISE, DEVICE_PRESS, building);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceByBuliding(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, building); //20231123
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceByBuliding(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, building);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorByBuliding(alarm, ALARM_ACT, TYPE_ACT_STOP, building);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceByBuliding(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, building);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT:        //两火和一消  20230412
        find = FindTwoFireAndHydrantByBuilding(alarm, building, 2);
        break;
    case LINK_LINK_TWO_HYDRANT:        //两  20240828
        find = FindTwoHydrantByBuilding(alarm, building);
        break;
    case LINK_LINK_FIRE_AND_HYDRANT:        //火和一消  20231116
        find = FindTwoFireAndHydrantByBuilding(alarm, building, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByBuilding(alarm, building, DEVICE_WIND_VALVE); //20230412
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE:     //两火或一阀
        find = FindTwoFireOrWindValveByBuilding(alarm, building, DEVICE_SMOKE_VALVE); //20230412
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find =  FindAnyAlarmExceptHandByBuliding(alarm, ALARM_FIRE, 2, building);
        break;
    default:
        break;
    }
    return find;

}

//20230412
uint8 FindAnyAlarmExceptHandBySmokeZone(union un_alarm alarm, uint8 alarmType, uint8 num, uint8 smokezone)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hand = 0;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HAND)
                {
                    hand = 1;
                }
                else
                {
                    cnt++;
                    if(cnt >= num)
                    {
                        return 1;
                    }
                }
                if(hand && cnt)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}


//20230412
uint8 FindTwoFireAndHydrantBysSmokeZone(union un_alarm alarm, uint8 smokezone, uint8 num)
{
    uint16 j;
    uint16 cnt = 0;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
            }
            else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant = 1;
            }
            if(hydrant && (cnt >= num))
            {
                return 1;
            }
        }
    }
    return 0;
}

//240828
uint8 FindTwoHydrantBysSmokeZone(union un_alarm alarm, uint8 smokezone)
{
    uint16 j;
    uint16 hydrant = 0;
    if((alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_HYDRANT)
            {
                hydrant ++;
            }
            if(hydrant >= 2)
            {
                return 1;
            }
        }
    }
    return 0;
}

//20230412
uint8 FindTwoFireOrWindValveBysSmokeZone(union un_alarm alarm, uint8 smokezone, uint8 DeviceType)
{
    uint16 j;
    uint16 cnt = 0;
    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250) && (alarm.Stru.AlarmType != ALARM_ACT))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
            {
                cnt++;
                if(cnt >= 2)
                {
                    return 1;
                }
            }
            else if((System.ShareLinkBuff[j].Stru.SensorType == TYPE_INOUTPUT) && (System.ShareLinkBuff[j].Stru.DeviceType == DEVICE_WIND_VALVE))
            {
                return 1;
            }

        }
    }
    return 0;
}
uint8 FindAnySensorBySmokeZone(union un_alarm alarm, uint8 alarmType, uint8 sensor, uint8 smokezone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.SensorType != sensor) && (alarm.Stru.SensorType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.SensorType == sensor)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}
uint8 FindAnyDeviceBySmokeZone(union un_alarm alarm, uint8 alarmType, uint8 device, uint8 smokezone)
{
    uint16 j;
    if((alarm.Stru.AlarmType != alarmType) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if((alarm.Stru.DeviceType != device) && (alarm.Stru.DeviceType != 250))
    {
        return 0;
    }
    for(j = 0; j < SHARE_LINK_MAX; j++)
    {
        if(System.ShareLinkBuff[j].Stru.SmokeZone ==  smokezone)
        {
            if(System.ShareLinkBuff[j].Stru.AlarmType == alarmType)
            {
                if(System.ShareLinkBuff[j].Stru.DeviceType == device)
                {
                    if (DEVICE_TEMP_VALVE == device)
                    {
                        if (TYPE_INPUT == System.ShareLinkBuff[j].Stru.SensorType)
                        {
                            return 1;
                        }
                    }
                    else
                    {
                        return 1;
                    }

                }
            }
        }
    }
    return 0;
}
uint8  MBusActBySameSmokeZone(union un_alarm alarm, uint8 channel, uint8 addr, uint8 actLog, uint8 smokeZone)
{
    uint16 j;
    uint8 find = 0;
//	uint16 cnt = 0;
    uint16 temp = 0;
    uint16 smoke = 0;
    if((alarm.Stru.SmokeZone !=  smokeZone) && (alarm.Stru.AlarmType != 250))
    {
        return 0;
    }
    if(alarm.Stru.SmokeZone == 0)
    {
        return 0;
    }
    switch(actLog)
    {
    case ALARM_LINK_ANY_FIRE:
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_FIRE, 1, smokeZone);
        break;
    case ALARM_LINK_ANY_ACT:
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_ACT, 1, smokeZone);
        break;
    case ALARM_LINK_ANY_FEEDBACK:
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_FEEDBACK, 1, smokeZone);
        break;
    case ALARM_LINK_ANY_SUPERVISE:
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_SUPERVISE, 1, smokeZone);
        break;
    case ALARM_LINK_TWO_FIRE :
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_FIRE, 2, smokeZone);
        break;
    case ALARM_LINK_TWO_SENSOR:
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        temp = 0;
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  smokeZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(temp == 0)
                    {
                        temp = System.ShareLinkBuff[j].Stru.SensorType;
                    }
                    else
                    {
                        if(System.ShareLinkBuff[j].Stru.SensorType != temp)
                        {
                            find = 1;
                            break;
                        }

                    }
                }
            }
        }
        break;
    case ALARM_LINK_SMOKE_TEMP://20230412
        if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != 250))
        {
            return 0;
        }
        for(j = 0; j < SHARE_LINK_MAX; j++)
        {
            if(System.ShareLinkBuff[j].Stru.FireZone ==  smokeZone)
            {
                if(System.ShareLinkBuff[j].Stru.AlarmType == ALARM_FIRE)
                {
                    if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_TEMP)
                    {
                        temp = 1;
                    }
                    else if(System.ShareLinkBuff[j].Stru.SensorType == TYPE_SMOKE)//20231122
                    {
                        smoke = 1;
                    }
                    if(smoke && temp)
                    {
                        find = 1;
                        break;
                    }
                }
            }
        }

        break;
    case ALARM_LINK_TWO_SUPERVISE  :
        find =  FindAnyAlarmBySmokeZone(alarm, ALARM_SUPERVISE, 2, smokeZone);
        break;

    case TYPE_LINK_ANY_SMOKE:
        find = FindAnySensorBySmokeZone(alarm, ALARM_FIRE, TYPE_SMOKE, smokeZone);
        break;
    case TYPE_LINK_ANY_TEMP:
        find = FindAnySensorBySmokeZone(alarm, ALARM_FIRE, TYPE_TEMP, smokeZone);
        break;
    case TYPE_LINK_ANY_HAND:
        find = FindAnySensorBySmokeZone(alarm, ALARM_FIRE, TYPE_HAND, smokeZone);
        break;
    case TYPE_LINK_ANY_HYDRANT:
        find = FindAnySensorBySmokeZone(alarm, ALARM_ACT, TYPE_HYDRANT, smokeZone);
        break;
    case TYPE_LINK_ANY_CURRENT:
        find = FindAnySensorBySmokeZone(alarm, ALARM_SUPERVISE, DEVICE_CURRENT, smokeZone);
        break;             // 水流指示
    case TYPE_LINK_ANY_PRESS :
        find = FindAnyDeviceBySmokeZone(alarm, ALARM_SUPERVISE, DEVICE_PRESS, smokeZone);
        break;              // 压力开关
    case LINK_LINK_ANY_SMOKE_VALVE:
        find = FindAnyDeviceBySmokeZone(alarm, ALARM_FEEDBACK, DEVICE_SMOKE_VALVE, smokeZone); //20231122
        break;
    case LINK_LINK_ANY_WIND_VALVE:
        find = FindAnyDeviceBySmokeZone(alarm, ALARM_FEEDBACK, DEVICE_WIND_VALVE, smokeZone);
        break;
    case LINK_LINK_ANY_GAS:     //气体启停
        find = FindAnySensorBySmokeZone(alarm, ALARM_ACT, TYPE_ACT_STOP, smokeZone);
        break;
    case LINK_LINK_TEMP_VALVE:  //防火阀
        find = FindAnyDeviceBySmokeZone(alarm, ALARM_FEEDBACK, DEVICE_TEMP_VALVE, smokeZone);
        break;
    case LINK_LINK_TWO_FIRE_AND_HYDRANT://20220828
        find = FindTwoFireAndHydrantBysSmokeZone(alarm, smokeZone, 2);
        break;
    case LINK_LINK_TWO_HYDRANT://20240828
        find = FindTwoHydrantBysSmokeZone(alarm, smokeZone);
        break;
    case LINK_LINK_FIRE_AND_HYDRANT://20231116
        find = FindTwoFireAndHydrantBysSmokeZone(alarm, smokeZone, 1);
        break;
    case LINK_LINK_TWO_FIRE_OR_WIND_VALVE://20220828
        find = FindTwoFireOrWindValveBysSmokeZone(alarm, smokeZone, DEVICE_WIND_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_OR_SMOKE_VALVE://20220828
        find = FindTwoFireOrWindValveBysSmokeZone(alarm, smokeZone, DEVICE_SMOKE_VALVE);
        break;
    case LINK_LINK_TWO_FIRE_EXCEPT_TWO_HAND://20230412
        find =  FindAnyAlarmExceptHandBySmokeZone(alarm, ALARM_FIRE, 2, smokeZone);
        break;
    default:
        break;
    }
    return find;


}
uint8 MBusManageLogic(union un_alarm alarm, uint8 channel, uint8 addr)
{
    uint8 actLog = 0;
    uint8 actClass = 0;
    uint16 fireZone;
    uint16 twinZone;
    uint16 spyZone;
    uint8 floor;
    uint8 unit;
    uint8 building;
    uint8 smokeZone;

    uint8 find = 0;
    fireZone = GetFireZone(channel, addr);
    twinZone = GetTwinZone(channel, addr);
    spyZone  = GetSpyZone(channel, addr);


    if(fireZone == 0)
    {
        fireZone = 65530;
    }
    if(twinZone == 0)
    {
        twinZone = 65530;
    }
    if(spyZone == 0)
    {
        spyZone = 65530;
    }

    smokeZone = GetSmokeZone(channel, addr); //20221130 change
    floor = GetFloor(channel, addr);
    unit =  GetUnit(channel, addr);
    building = GetBuilding(channel, addr);

    actClass = SensorAttribute[channel][addr].Sensor.Module.ActLog;
    actLog = actClass & 0x1f;   //逻辑动作
    actClass >>= 5;    //逻辑类
//	if((0 == fireZone)&&(twinZone == 0))  //20231116 add
//	{
//		return 0;
//	}
    switch(actClass)
    {
    case FIREZONE_SAME:   //相同防火分区
        find = MBusActBySameFireZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    case FIREZONE_CORRELATE:        //相关防火分区
        find = MBusActByCorrelateFireZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    case FIREZONE_ANY:        //相同层改成任意区
//            find = MBusActBySameFloor(alarm,channel,addr,actLog,building,unit,floor);
        find = MBusActByAnyFireZone(alarm, channel, addr, actLog);
        break;
    case FLOOR_CORRELATE:        //相关层
        find = MBusActByCorrelateFloor(alarm, channel, addr, actLog, building, unit, floor);
        break;
    case UNIT_SAME:        //相同单元
        find = MBusActBySameUint(alarm, channel, addr, actLog, building, unit);
        break;
    case BUIILDING_SAME:        //相同栋
        find = MBusActBySameBuilding(alarm, channel, addr, actLog, building);
        break;
    case SMOKEZONE_SAME:    //相同防烟分区
        find = MBusActBySameSmokeZone(alarm, channel, addr, actLog, smokeZone);
        break;
    case FIREZONE_HALF:
        find = MBusActByHalfFireZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    default:
        find = 0;
        break;
    }
    return find;
}

uint8 MBusManageSpyLogic(union un_alarm alarm, uint8 channel, uint8 addr)
{
    uint8 actLog = 0;
    uint8 actClass = 0;
    uint16 spyZone;
    uint16 twinZone;
    uint16 fireZone;
    uint8 find = 0;
    spyZone = GetSpyZone(channel, addr);
    twinZone = GetTwinZone(channel, addr);
    fireZone = GetFireZone(channel, addr);
    if(fireZone == 0)//20231122add
    {
        fireZone = 65530;
    }
    if(twinZone == 0)
    {
        twinZone = 65530;
    }
    if(spyZone == 0)
    {
        spyZone = 65530;
    }
    actClass = SensorAttribute[channel][addr].Sensor.Module.SpyActLog;

    actLog = actClass & 0x1f;   //逻辑动作
    actClass >>= 5;    //逻辑类
    if(spyZone == 0)  //20231116 add
    {
        return 0;
    }
    switch(actClass)
    {
    case FIREZONE_SAME:   //相同防火分区
        find = MBusActBySameSpyZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    case FIREZONE_CORRELATE:        //相关防火分区
        find = MBusActByCorrelateSpyZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    case FIREZONE_HALF:
        find = MBusActBySameHalfSpyZone(alarm, channel, addr, actLog, fireZone, twinZone, spyZone);
        break;
    case FIREZONE_ANY:        //相同层改成任意区
        find = MBusActByAnyFireZone(alarm, channel, addr, actLog);
        break;
    default:
        find = 0;
        break;
    }
    return find;
}
//先遍历多有的模块，根据模块找逻辑关系，然后再遍历所有报警数据
void MBusLinkageAutoAct(union un_alarm alarm, uint8 channel, uint8 add)
{
    uint16 i;
    uint8 find = 0;
    uint8 findSpy = 0;
    uint8 result = 0;
//	uint8 actLog;
//	uint8 actClass;
    uint8 addr;

    if(add == 0)
    {
        return ;
    }
    if(channel >= LOOP_MAX)
    {
        return ;
    }

    if((alarm.Stru.AlarmType == ALARM_FIRE) || (alarm.Stru.AlarmType == ALARM_ACT) || (alarm.Stru.AlarmType == ALARM_SUPERVISE) || (alarm.Stru.AlarmType == ALARM_FEEDBACK))
    {
    }
    else if(alarm.Stru.AlarmType == 250)
    {

    }
    else
    {
        return;
    }
    for(i = 0; i < Bus[channel].ControlModuleNum; i++) //启动
    {
        addr = Bus[channel].ControlModuleArray[i];
        if((addr > ADDR_MAX) || (addr == 0)) //20210302
        {
            continue;
        }
        else
        {
            addr--;
        }
        //如果是模式3，不参与联动，这是专门为复位红外对射等设备准备的  20240919
        if(IsModel3Module(channel, addr))
            continue;
        find = 0;
        findSpy = 0;
        if(SensorAttribute[channel][addr].SensorType == TYPE_SOUND_LIGHT)
        {
            if(System.bSoundAuto || System.bAuto)
            {
                if(((SensorAttribute[channel][addr].Isolate == 0) || (SensorAttribute[channel][addr].Isolate == 3)))
                {
                    find = MBusManageLogic(alarm, channel, addr);
                    findSpy = MBusManageSpyLogic(alarm, channel, addr);

                }
            }
        }
        else if(System.bAuto)  //mukuai
        {

            if((SensorAttribute[channel][addr].SensorType == TYPE_DIRECT_MODULE) || (SensorAttribute[channel][addr].SensorType == TYPE_OUTPUT) || (SensorAttribute[channel][addr].SensorType == TYPE_INOUTPUT) || (SensorAttribute[channel][addr].SensorType == TYPE_OPEN) || (SensorAttribute[channel][addr].SensorType == TYPE_BI_OPEN) || (SensorAttribute[channel][addr].SensorType == TYPE_SHUT))
            {
                if(SensorAttribute[channel][addr].Sensor.Module.bOutAct)
                {
                    continue;
                }

                if(((SensorAttribute[channel][addr].Isolate == 0) || (SensorAttribute[channel][addr].Isolate == 3)))
                {
                    find = MBusManageLogic(alarm, channel, addr);
                    findSpy = MBusManageSpyLogic(alarm, channel, addr);
                }
            }
        }
				//两个逻辑之间是与还是或
        if(SensorAttribute[channel][addr].Trait & 0x02)
        {
					//或逻辑
            if(find || findSpy)
            {
                result = 1;
            }
            else
            {
                result = 0;
            }
        }
        else
        {
					//与逻辑
            if(find && findSpy)
            {
                result = 1;
            }
            else
            {
                if(find)//20230627
                {
                    alarm.Stru.AlarmType = 250;
                    alarm.Stru.SensorType = 250;
                    alarm.Stru.DeviceType = 250;  //20231221
                    if(MBusManageSpyLogic(alarm, channel, addr))
                    {
                        result = 1;
                    }
                    else
                    {
                        result = 0;
                    }
                }
                else if(findSpy)//20230627
                {
                    alarm.Stru.AlarmType = 250;
                    alarm.Stru.SensorType = 250;
                    alarm.Stru.DeviceType = 250;  //20231221
                    if(MBusManageLogic(alarm, channel, addr))
                    {
                        result = 1;
                    }
                    else
                    {
                        result = 0;
                    }
                }
                else
                {
                    result = 0;
                }
            }
            find = 0;
            findSpy = 0;
        }
        if(result)
        {

            if(SensorAttribute[channel][addr].Sensor.Module.bOutAct)
            {
                continue;
            }
            if(SensorAttribute[channel][addr].Sensor.Module.Delay)
            {
                if(SensorAttribute[channel][addr].bDelay)
                {
                    continue;
                }
                SensorAttribute[channel][addr].Sensor.Module.DelaySecond = Timer.SecondCount;// SensorAttribute[channel][addr].Sensor.Module.Delay;
                SensorAttribute[channel][addr].bDelay = 1;
                NeatenAlarmInfo(channel, addr + 1, 0, 0, ALARM_DELAY, SensorAttribute[channel][addr].SensorType, ADD);
            }
            else
            {
                SensorAttribute[channel][addr].bDelay = 0;
                if(SensorAttribute[channel][addr].Sensor.Module.ControlByte == 0)
                {
//                    SensorAttribute[channel][addr].bSendControlByte = 1;
                    SensorAttribute[channel][addr].Sensor.Module.ControlByte = 1;
                    Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlModuleArray[i];
                    if(++Bus[channel].ControlTail > ADDR_MAX)
                    {
                        Bus[channel].ControlTail = 0;
                    }
                }
            }
        }
    }
}



void MBusDealwithModuleDelay(uint8 channel)
{
    uint16 i;
    uint8 addr;
    if(System.bAuto || System.bSoundAuto)
    {
        for(i = 0; i < Bus[channel].ControlModuleNum; i++) //启动
        {
            addr = Bus[channel].ControlModuleArray[i];
            if((addr > ADDR_MAX) || (addr == 0))
            {
                continue;
            }
            else
            {
                if(addr)
                {
                    addr--;
                }
                else
                {
                    continue;  //20210309
                }
            }
            if(SensorAttribute[channel][addr].bDelay)
            {
                if(((SensorAttribute[channel][addr].SensorType == TYPE_SOUND_LIGHT) && System.bSoundAuto) || System.bAuto)
                {
                    if(SecondOver(SensorAttribute[channel][addr].Sensor.Module.DelaySecond, SensorAttribute[channel][addr].Sensor.Module.Delay))
                    {
                        if(SensorAttribute[channel][addr].Sensor.Module.ControlByte == 0)
                        {
                            SensorAttribute[channel][addr].Sensor.Module.ControlByte = 1;
                            Bus[channel].ControlBuff[Bus[channel].ControlTail] = addr + 1;
                            if(++Bus[channel].ControlTail > ADDR_MAX)
                            {
                                Bus[channel].ControlTail = 0;
                            }
                        }
                    }
                }
            }
        }
    }
}



//设置消火栓的灯
void MBusHydrantLedAct(union un_alarm alarm, uint8 channel)
{
    uint8 i, find = 0;
//	uint8 actLog;
    uint8 actClass;
    uint8 addr;
    uint8 add;
    if(channel >= LOOP_MAX)
    {
        return ;
    }
    if(alarm.Stru.AlarmType & 0x80)
    {
        add = 0;
    }
    else
    {
        add = 1;
    }
    alarm.Stru.AlarmType &= 0x7f;
    if(alarm.Stru.AlarmType == ALARM_FEEDBACK)
    {
        for(i = 0; i < Bus[channel].ControlModuleNum; i++) //启动
        {
            addr = Bus[channel].ControlModuleArray[i];
            if(addr > ADDR_MAX)
            {
                continue;
            }
            else
            {
                addr--;
            }
            find = 0;
            if(SensorAttribute[channel][addr].SensorType == TYPE_HYDRANT)
            {
                if(SensorAttribute[channel][addr].Sensor.Module.bOutAct && add)
                {
                    continue;
                }
                if(((SensorAttribute[channel][addr].Isolate == 0) || (SensorAttribute[channel][addr].Isolate == 3)))
                {
                    actClass = SensorAttribute[channel][addr].Sensor.Module.ActLog;
//                    actLog = actClass & 0x1f;   //逻辑动作
                    actClass >>= 5;    //逻辑类
                    find = MBusHydrantActLedLookup(alarm, 0, channel, addr, actClass, ALARM_FEEDBACK);
                }
            }
            if(find)
            {
                find = 0;
                if(SensorAttribute[channel][addr].Sensor.Module.bOutAct && add)
                {
                    continue;
                }
                if(add)
                {
                    if(SensorAttribute[channel][addr].Sensor.Module.ControlByte == 0)
                    {
                        SensorAttribute[channel][addr].Sensor.Module.ControlByte = 1;
                        Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlModuleArray[i];
                        if(++Bus[channel].ControlTail > ADDR_MAX)
                        {
                            Bus[channel].ControlTail = 0;
                        }
                    }
                }
                else
                {
                    if(SensorAttribute[channel][addr].Sensor.Module.ControlByte)
                    {
                        SensorAttribute[channel][addr].Sensor.Module.ControlByte = 0;
                        Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlModuleArray[i];
                        if(++Bus[channel].ControlTail > ADDR_MAX)
                        {
                            Bus[channel].ControlTail = 0;
                        }
                    }
                }
            }
        }
    }
}



void MBusAutoLedAct(union un_alarm alarm, uint8 channel)
{
    uint16 i;
//	uint8 actLog;
//	uint8 actClass;
    uint8 addr;
    uint8 add;
    if(channel >= LOOP_MAX)
    {
        return ;
    }
    if(alarm.Stru.Channel != (System.BusAddress + CHANNEL_GAS))
    {
        return ;
    }
    if(alarm.Stru.AlarmType & 0x80)
    {
        add = 0;
    }
    else
    {
        add = 1;
    }
    alarm.Stru.AlarmType &= 0x7f;
    if((alarm.Stru.AlarmType == ALARM_ACT) && (alarm.Stru.SensorType == TYPE_AUTO  || alarm.Stru.SensorType == TYPE_AUTO_INDICATOR))
    {
        for(i = 0; i < Bus[channel].ControlModuleNum; i++) //启动
        {
            addr = Bus[channel].ControlModuleArray[i];
            if(addr > ADDR_MAX)
            {
                continue;
            }
            else
            {
                addr--;
            }
            if(SensorAttribute[channel][addr].SensorType == TYPE_ACT_STOP  || SensorAttribute[channel][addr].SensorType == TYPE_AUTO_INDICATOR)
            {


//                if(SensorAttribute[channel][addr].Sensor.Module.bOutAct && add)
//                {
//                    continue;
//                }
                if(add)
                {
//                    if(SensorAttribute[channel][addr].ControlByte == 0)
                    if(1)
                    {
                        SensorAttribute[channel][addr].Sensor.Module.ControlByte = 1;
                        Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlModuleArray[i];
                        if(++Bus[channel].ControlTail > ADDR_MAX)
                        {
                            Bus[channel].ControlTail = 0;
                        }
                    }
                }
                else
                {
                    if(1)
//                    if(SensorAttribute[channel][addr].ControlByte)
                    {
                        SensorAttribute[channel][addr].Sensor.Module.ControlByte = 0;
                        Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlModuleArray[i];
                        if(++Bus[channel].ControlTail > ADDR_MAX)
                        {
                            Bus[channel].ControlTail = 0;
                        }
                    }
                }
            }
        }
    }
}


uint8 MBusQueryValue(uint8 channel, uint8 addr)
{
    uint8 buff[2];
    if(SensorAttribute[channel][addr - 1].SensorType == TYPE_SMOKE)
    {
        buff[0] = RET_VALUE1 + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.Value1 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
        OS_Delay(8);
        buff[0] = RET_VALUE2 + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.Value2 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
        OS_Delay(8);
        buff[0] = RET_AVE + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.Average = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TEMP)
    {
        buff[0] = RET_TEMP1 + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Temp.ValueOut = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_AVE_TEMP + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Temp.Average = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_METHANE) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_CO))
    {
        buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Methane.Value1 = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_AVE + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel); //2080912 add adjust value
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Methane.Value2 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_GATE + 0x40;
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel); //2080912 add adjust value
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Gate8 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }

    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_CREEPAGE)
    {
        buff[0] = RET_VALUE1 + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Leak.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_AVE + 0x80;//20190522
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Leak.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if((SensorAttribute[channel][addr - 1].SensorType == TYPE_CREEPAGE_4) || (SensorAttribute[channel][addr - 1].SensorType == TYPE_COMPLEX))
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VOLTAGE)
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[5] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VOLTAGE)
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_ONE_VA)
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_CURRENT)
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_TRI_VA)
    {
        buff[0] = RET_VALUE_1A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_1C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2A + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2B + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE_2C + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[5] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        //20240428 增加三路电流
        OS_Delay(10);
        buff[0] = RET_VALUE_POWER_CA + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[6] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_POWER_CB + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[7] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE_POWER_CC + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[8] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_PRESSURE)
    {
        buff[0] = RET_VALUE1 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value1 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_VALUE2 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value2 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_INTERFACE)//20230321
    {
        buff[0] = RET_VALUE1 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value1 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_CLOSE)
    {
        buff[0] = RET_VALUE2 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value2 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_BI_CLOSE)
    {
        buff[0] = RET_VALUE1 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value1 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_VALUE2 + 0x40;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Module.Value2 = Bus[channel].ReceiveBuff[0];
        }
        else
        {
            return NOK;
        }
    }
    else if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
    {
        buff[0] = RET_POWER_BATTERY1 + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_POWER_BATTERY2 + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(10);
        buff[0] = RET_POWER_DISCHARGE_CURRENT + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_POWER_DISCHARGE_VOLT + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(10);
        buff[0] = RET_POWER_CHARGE_VOLT + 0x80;   //返回二个字节
        MBusCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    return OK;

}



//仅仅初始化编程数据，防止未编程以后，会初始化sensortype，在防火门复位以后，以前未编程的，会马上报故障

void MBusInitPorg(uint8 channel)
{
    uint16 i;
    for(i = 0; i < ADDR_MAX; i++)
    {
        SensorAttribute[channel][i].SensorType = Bus[channel].ProgData[i].Stru.SensorType;         //类型
    }
}

void FaultRedisplay(uint8 channel)
{
    uint16 address;
    MBusInitPorg(channel);
    for(address = 0; address < 250; address++)
    {
        if((SensorAttribute[channel][address].SensorType != 0) && (SensorAttribute[channel][address].SensorType != 0xff))
        {
            if(SensorAttribute[channel][address].bFault)
            {
                NeatenAlarmInfo(channel, address + 1, 0, 0, ALARM_FAULT, SensorAttribute[channel][address].SensorType, 1);
            }
        }
    }
}
void MBusInit(uint8 channel)
{

    uint16 i;
    Bus[channel].Null = 1;
    Bus[channel].DisplayNum = 0;
    Bus[channel].ControlModuleNum = 0;
    Bus[channel].DataVerify = 0xffff;

    for(i = 0; i < ADDR_MAX; i++)
    {
        SensorAttribute[channel][i].SensorType = Bus[channel].ProgData[i].Stru.SensorType;         //类型
        if(Bus[channel].ProgData[i].Stru.SensorType == TYPE_DISPLAY)
        {
            Bus[channel].DisplayArray[Bus[channel].DisplayNum++] = i;
            if(Bus[channel].DisplayNum > ADDR_MAX)
            {
                Bus[channel].DisplayNum = ADDR_MAX;
            }
        }
        else if((Bus[channel].ProgData[i].Stru.SensorType == TYPE_DIRECT_MODULE)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_HYDRANT)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_ACT_STOP)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_SOUND_LIGHT)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_INOUTPUT)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_OUTPUT)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_OPEN)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_BI_OPEN)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_SHUT)
                || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_AUTO_INDICATOR)
               )
        {
            Bus[channel].ControlModuleArray[Bus[channel].ControlModuleNum++] = i + 1;
            if(Bus[channel].ControlModuleNum > ADDR_MAX)
            {
                Bus[channel].ControlModuleNum = ADDR_MAX;
            }
        }
        else if(Bus[channel].ProgData[i].Stru.SensorType == TYPE_CONTROLLER)
        {
            if(Bus[channel].ProgData[i].Stru.Device.Controller.Book[0] || Bus[channel].ProgData[i].Stru.Device.Controller.Book[1] || Bus[channel].ProgData[i].Stru.Device.Controller.Book[2] || Bus[channel].ProgData[i].Stru.Device.Controller.Book[3])
                Bus[channel].BookArray[Bus[channel].BookNum++] = i;
            if(Bus[channel].BookNum > ADDR_MAX)
            {
                Bus[channel].BookNum = ADDR_MAX;
            }
        }


//以下5行删除，以后直接从编程数据里面取
//        SensorAttribute[channel][i].FireZone = Bus[channel].ProgData[i].Stru.FireZone ;                   //分区
//        SensorAttribute[channel][i].Unit = Bus[channel].ProgData[i].Stru.Unit;                   //分区
//        SensorAttribute[channel][i].Floor = Bus[channel].ProgData[i].Stru.Floor;                   //分区
//        SensorAttribute[channel][i].Building = Bus[channel].ProgData[i].Stru.Buliding;                   //分区
//        SensorAttribute[channel][i].SmokeZone = Bus[channel].ProgData[i].Stru.SmokeZone ;                   //分





        //			SensorAttribute[channel][i].TwinZone = Bus[channel].ProgData[i].Stru.Device.Module.TwinZone;                   //分区



        SensorAttribute[channel][i].bProgram = 1;
        SensorAttribute[channel][i].bActive = 1;//(prog.data[i].Trait >> 1)&0x03;
//			SensorAttribute[channel][j*READ_MAX + i].TypeVerify = prog.data[i].SensorType;
//			SensorAttribute[channel][j*READ_MAX + i].Version = 0;

        //当编程为输出时，如果编程为“复位启动”，需要把下发到模块的类型改为电平模式，防止1058b误以为是脉冲模式，老模块没有问题
        if(((Bus[channel].ProgData[i].Stru.SensorType == TYPE_INOUTPUT) || (Bus[channel].ProgData[i].Stru.SensorType == TYPE_OUTPUT))
                && IsModel3Module(channel, i))
        {
            SensorAttribute[channel][i].Trait = Bus[channel].ProgData[i].Stru.Trait & ( ~ (1 << TRAIT_INPUT_MODE2 | 1 << TRAIT_OUTPUT_MODE));
        }
        else
            SensorAttribute[channel][i].Trait = Bus[channel].ProgData[i].Stru.Trait;
        SensorAttribute[channel][i].Trait = Bus[channel].ProgData[i].Stru.Trait;
        SensorAttribute[channel][i].bFire = 0;
        SensorAttribute[channel][i].bPreFire = 0;

        SensorAttribute[channel][i].bFault = 0;//20240113
        SensorAttribute[channel][i].bTypeError = 0;
        SensorAttribute[channel][i].bDelay = 0;//20201229

        SensorAttribute[channel][i].bSendControlByte = 0;
        SensorAttribute[channel][i].bSendReset = 0;
        SensorAttribute[channel][i].Isolate = Bus[channel].ProgData[i].Stru.Active;//(prog.data[i].Trait >> 1)&0x03; ;// prog.data[i].Trait>>6; //20141216
        SensorAttribute[channel][i].bSendPatrol = 1;
//			if(ResetStatus[channel] == 0x55)
//			{
//				SensorAttribute[channel][i].bSendTypeVerify = 0;
//			}
//			else
//			{
        SensorAttribute[channel][i].bSendTypeVerify = 1;
//			}
        SensorAttribute[channel][i].bSendAskVersion = 0;
//			SensorAttribute[channel][i].bSendClearLed = 0;
        SensorAttribute[channel][i].bSendTrait = 0;


        if(Bus[channel].Capacity > ADDR_MAX)
        {
            Bus[channel].Capacity = ADDR_MAX;
        }
        if(i > Bus[channel].Capacity)
        {
            SensorAttribute[channel][i].SensorType = 0;
        }

        //      以下所有的智能模块共用发送的命令状态
        switch(SensorAttribute[channel][i].SensorType)
        {
        case TYPE_SMOKE:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Gate8 = System.SmokeGate;  //门限
            SensorAttribute[channel][i].Sensor.Smoke.Average = 0;              //平均值
            SensorAttribute[channel][i].Sensor.Smoke.Value1 = 0;               //检测值1
            SensorAttribute[channel][i].Sensor.Smoke.Value2 = 0;               //检测值2
            SensorAttribute[channel][i].Sensor.Smoke.bSensorErr = 0;        //传感器故障
            SensorAttribute[channel][i].Sensor.Smoke.bGateErr = 0;          //门限错误
            //以下为命令状态
            SensorAttribute[channel][i].bSendAskValueAve = 1;//0;20240125 change          //发送平均值
//					SensorAttribute[channel][i].bSendAskValue1 = 0;       //发送检测1
//					SensorAttribute[channel][i].bSendAskValue2 = 0;       //发前检测2
            SensorAttribute[channel][i].bSendGate8 = 1;         //
            SensorAttribute[channel][i].Sensor.Smoke.InLineFaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Smoke.InLine2FaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].bFourSensor = 0;

            break;
        case TYPE_METHANE:
        case TYPE_CO:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].bDelay = 0;
            SensorAttribute[channel][i].Sensor.Methane.Delay = Bus[channel].ProgData[i].Stru.Device.Detector.Delay;
            SensorAttribute[channel][i].Gate8 = 0;// System.MethaneGate;  //门限
            SensorAttribute[channel][i].Sensor.Methane.Value1 = 0;               //检测值1
            SensorAttribute[channel][i].Sensor.Methane.Value2 = 0;               //检测值2
            SensorAttribute[channel][i].Sensor.Methane.bSensorErr = 0;        //传感器故障
            SensorAttribute[channel][i].Sensor.Methane.bGateErr = 0;          //门限错误
            if(SensorAttribute[channel][i].SensorType == TYPE_CO)
            {
                SensorAttribute[channel][i].Sensor.Methane.Gate16 = 20;//100;  //门限
            }
            else
            {
                SensorAttribute[channel][i].Sensor.Methane.Gate16 = 3000;  //门限
            }

            //以下为命令状态
            SensorAttribute[channel][i].bSendTime = 1;
            SensorAttribute[channel][i].Sensor.Methane.InLineFaultTime = NORMAL_STATUS;

            break;
        case TYPE_TEMP:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Gate8 = System.TempGate;                //智能探测器  温度阈值
            SensorAttribute[channel][i].Sensor.Temp.ValueOut = 0;            //外温
            SensorAttribute[channel][i].Sensor.Temp.ValueIn = 0;             //内温
            SensorAttribute[channel][i].Sensor.Temp.bSensorErr = 0;       //传感器故障
            SensorAttribute[channel][i].bSendGate8 = 1;
//					SensorAttribute[channel][i].bSendAskValueAve = 0;
//					SensorAttribute[channel][i].bSendAskValue1 = 0;       //发送检测1
//					SensorAttribute[channel][i].bSendAskValue2 = 0;       //发前检测2
            SensorAttribute[channel][i].Sensor.Smoke.InLineFaultTime = NORMAL_STATUS;

            break;

        case TYPE_HAND:
        case TYPE_HYDRANT:
        case TYPE_INPUT:
        case TYPE_INTERFACE:
        case TYPE_OUTPUT:
        case TYPE_INOUTPUT:
        case TYPE_DIRECT_MODULE:
        case TYPE_SOUND_LIGHT:
//                case TYPE_CLOSE:
//                case TYPE_BI_CLOSE:
        case TYPE_OPEN:
        case TYPE_BI_OPEN:
        case TYPE_SHUT:
        case TYPE_AUTO:
        case TYPE_LAMP:
        case TYPE_AUTO_INDICATOR:
        case TYPE_ACT_STOP:
        case TYPE_PRESSURE:    //20190930
        case TYPE_SPEAKER:     //20190930
        case TYPE_BUS_GATEWAY:
        case TYPE_BUS_DIRVE:   //20181211
        case TYPE_BUS_POWER:
        case TYPE_PRESS_GATEWAY:

        case TYPE_CO_GATEWAY://20230527

        case TYPE_INDICATOR_LIGHT:
        case TYPE_INDICATOR_LIGHT_D:
        case TYPE_FLOODLIGHT:    //20200520
        case TYPE_EPS:
        case TYPE_INDICATOR_FLOOR:
        case TYPE_INDICATOR_FLOOR_D://20211116
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Module.ControlByte = 0;
            SensorAttribute[channel][i].Sensor.Module.DeviceType = Bus[channel].ProgData[i].Stru.Device.Module.DeviceType ;
            SensorAttribute[channel][i].Sensor.Module.ActLog = Bus[channel].ProgData[i].Stru.Device.Module.ActLog;
            SensorAttribute[channel][i].Sensor.Module.Delay = Bus[channel].ProgData[i].Stru.Device.Module.Delay;
//           SensorAttribute[channel][i].Sensor.Module.SpyZone = Bus[channel].ProgData[i].Stru.Device.Module.SpyZone;             //独立分区  20210907
            SensorAttribute[channel][i].Sensor.Module.SpyActLog = Bus[channel].ProgData[i].Stru.Device.Module.SpyActLog;          //独立


            SensorAttribute[channel][i].Sensor.Module.bInputLineFault = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputAct = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutLineFault = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutAct = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputAct2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutAct2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputLineFault2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutLineFault2 = 0;

            if(SensorAttribute[channel][i].SensorType == TYPE_INTERFACE)
            {
                SensorAttribute[channel][i].Gate8 = Bus[channel].ProgData[i].Stru.Device.Module.ActLog;
                SensorAttribute[channel][i].bSendGate8 = 1;
            }
            if((SensorAttribute[channel][i].SensorType == TYPE_CO_GATEWAY) || (SensorAttribute[channel][i].SensorType == TYPE_BUS_GATEWAY) || (SensorAttribute[channel][i].SensorType == TYPE_PRESS_GATEWAY)) //20230527
            {
                SensorAttribute[channel][i].Gate8 = Bus[channel].ProgData[i].Stru.Device.Module.ActLog;
                SensorAttribute[channel][i].bSendGate8 = 1;
            }
            if(SensorAttribute[channel][i].SensorType == TYPE_EPS)
            {
//                        SensorAttribute[channel][i].Gate8 = Bus[channel].ProgData[i].Stru.Device.Module.DeviceType;
//                        SensorAttribute[channel][i].bSendGate8 = 1;
//                SensorAttribute[channel][i].Gate16 =  Bus[channel].ProgData[i].Stru.Device.Module.TwinZone;
//                SensorAttribute[channel][i].Gate16L =  Bus[channel].ProgData[i].Stru.Device.Module.SpyZone;
                SensorAttribute[channel][i].bSendGate16 = 1;
                SensorAttribute[channel][i].bSendGate16L = 1;
            }
            if((SensorAttribute[channel][i].SensorType == TYPE_OUTPUT) || (SensorAttribute[channel][i].SensorType == TYPE_INOUTPUT))
            {
                if((SensorAttribute[channel][i].Sensor.Module.DeviceType == DEVICE_SPEAKER) || (SensorAttribute[channel][i].Sensor.Module.DeviceType == DEVICE_ALARM) || (SensorAttribute[channel][i].Sensor.Module.DeviceType == DEVICE_SOUND_LIGHT))
                {
                    SensorAttribute[channel][i].Trait |= 0x04;  //interval  20220728
                }
            }
            SensorAttribute[channel][i].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.InLine2FaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.OutLine2FaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.DoorFaultTime = NORMAL_STATUS;
            break;
        case TYPE_CLOSE:
        case TYPE_BI_CLOSE:


            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Module.Value1 = 0;
            SensorAttribute[channel][i].Sensor.Module.Value2 = 0;
            SensorAttribute[channel][i].Gate8 = System.CloseGate;
            SensorAttribute[channel][i].bSendGate8 = 1;
            SensorAttribute[channel][i].Sensor.Module.ControlByte = 0;
            SensorAttribute[channel][i].Sensor.Module.DeviceType = Bus[channel].ProgData[i].Stru.Device.Module.DeviceType ;
            SensorAttribute[channel][i].Sensor.Module.ActLog = Bus[channel].ProgData[i].Stru.Device.Module.ActLog;
            SensorAttribute[channel][i].Sensor.Module.Delay = Bus[channel].ProgData[i].Stru.Device.Module.Delay;
            SensorAttribute[channel][i].Sensor.Module.bInputLineFault = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputAct = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutLineFault = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutAct = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputAct2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutAct2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bInputLineFault2 = 0;
            SensorAttribute[channel][i].Sensor.Module.bOutLineFault2 = 0;
            SensorAttribute[channel][i].Sensor.Module.InLineFaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.OutLineFaultTime = NORMAL_STATUS;
            SensorAttribute[channel][i].Sensor.Module.InLine2FaultTime = NORMAL_STATUS;

            break;
        case TYPE_DISPLAY:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Display.bSendAlarm = 0;
            SensorAttribute[channel][i].Sensor.Display.FaultHead = 0;
            SensorAttribute[channel][i].Sensor.Display.FireHead = 0;
            SensorAttribute[channel][i].Sensor.Display.Area = Bus[channel].ProgData[i].Stru.Device.Display.Area;
            SensorAttribute[channel][i].Sensor.Display.Mode = Bus[channel].ProgData[i].Stru.Device.Display.Mode;//.Area;
            SensorAttribute[channel][i].Sensor.Display.FaultCount = 0;
//                        SensorAttribute[channel][i].Sensor.Display.bSendNote1 = 0;
//                        SensorAttribute[channel][i].Sensor.Display.bSendNote2 = 0;
//                        SensorAttribute[channel][i].Sensor.Display.bSendTime = 0;
            break;
        case TYPE_CONTROLLER://20211018
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Controller.Type = 0;
            SensorAttribute[channel][i].Sensor.Controller.Book[0] = Bus[channel].ProgData[i].Stru.Device.Controller.Book[0];
            SensorAttribute[channel][i].Sensor.Controller.Book[1] = Bus[channel].ProgData[i].Stru.Device.Controller.Book[1];
            SensorAttribute[channel][i].Sensor.Controller.Book[2] = Bus[channel].ProgData[i].Stru.Device.Controller.Book[2];
            SensorAttribute[channel][i].Sensor.Controller.Book[3] = Bus[channel].ProgData[i].Stru.Device.Controller.Book[3];


            break;
        case  TYPE_CREEPAGE_4:
        case  TYPE_CREEPAGE:
        case  TYPE_COMPLEX:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Leak.bLeak1 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bLeak2 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bLeak3 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bLeak4 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bTemp1 = 0;  //20190523 add 要不复位不报警
            SensorAttribute[channel][i].Sensor.Leak.bTemp2 = 0;  //20190623 add

            SensorAttribute[channel][i].Sensor.Leak.bSensorErr1 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bSensorErr2 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bSensorErr3 = 0;
            SensorAttribute[channel][i].Sensor.Leak.bSensorErr4 = 0;
//                        if(SensorAttribute[channel][i].SensorType == TYPE_CREEPAGE_4)
//                        {
//                            SensorAttribute[channel][i].bSendGate8 = 0;
//                        }
//                        else
//                        {
            SensorAttribute[channel][i].bSendGate8 = 1;
//                        }
//                        SensorAttribute[channel][i].bSendGate8 = 1;
            SensorAttribute[channel][i].bSendGate16 = 1;
            SensorAttribute[channel][i].Gate8 = Bus[channel].ProgData[i].Stru.Device.Detector.Gate1;
            SensorAttribute[channel][i].Sensor.Leak.Gate16 = Bus[channel].ProgData[i].Stru.Device.Detector.Gate2;
            SensorAttribute[channel][i].Sensor.Leak.Value[0] = 0;
            SensorAttribute[channel][i].Sensor.Leak.Value[1] = 0;
            SensorAttribute[channel][i].Sensor.Leak.Value[2] = 0;
            SensorAttribute[channel][i].Sensor.Leak.Value[3] = 0;
            break;
//                case  TYPE_ONE_VA:
        case  TYPE_TRI_VA:
//                case  TYPE_TRI_V:
//                case  TYPE_ONE_V:
        case  TYPE_TRI_VOLTAGE:  //三相双电压
        case  TYPE_ONE_VOLTAGE:   //单相双电压
        case  TYPE_TRI_CURRENT:   //三相三电流
        case  TYPE_ONE_VA:
            Bus[channel].Null = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[0] = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[1] = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[2] = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[3] = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[4] = 0;
            SensorAttribute[channel][i].Sensor.Power.Value[5] = 0;
            SensorAttribute[channel][i].Sensor.Power.Gate16 =  Bus[channel].ProgData[i].Stru.Device.Detector.Gate2;
            SensorAttribute[channel][i].Sensor.Power.Gate16L =  Bus[channel].ProgData[i].Stru.Device.Detector.Gate1;
            SensorAttribute[channel][i].bSendGate16 = 1;
            SensorAttribute[channel][i].bSendGate16L = 1;
            SensorAttribute[channel][i].Sensor.Power.bTotalOverloadErr = 0;
            SensorAttribute[channel][i].Sensor.Power.bSensorErr2 = 0;
            SensorAttribute[channel][i].Sensor.Power.bSensorErr3 = 0;

            SensorAttribute[channel][i].Sensor.Power.bErrVoltage = 0;
            SensorAttribute[channel][i].Sensor.Power.bLowVoltage = 0;
            SensorAttribute[channel][i].Sensor.Power.bHighVoltage = 0;
            SensorAttribute[channel][i].Sensor.Power.bLowVoltage2 = 0;
            SensorAttribute[channel][i].Sensor.Power.bHighVoltage2 = 0;
            SensorAttribute[channel][i].Sensor.Power.bOverLoadingA = 0;
            SensorAttribute[channel][i].Sensor.Power.bOverLoadingB = 0;
            SensorAttribute[channel][i].Sensor.Power.bOverLoadingC = 0;
            SensorAttribute[channel][i].Sensor.Power.bLackVoltage = 0;
            SensorAttribute[channel][i].Sensor.Power.bNoVoltage = 0;
            SensorAttribute[channel][i].Sensor.Power.bLackVoltage2 = 0;
            SensorAttribute[channel][i].Sensor.Power.bNoVoltage2 = 0;

            break;
        default:
            SensorAttribute[channel][i].SensorType = TYPE_NO;
            SensorAttribute[channel][i].bProgram = 0;
            SensorAttribute[channel][i].bActive = 0;
            if(System.bUnProgramCheck == 0)
            {
                SensorAttribute[channel][i].Isolate = TRAIT_UNCHECK;
                SensorAttribute[channel][i].bSendTypeVerify = 0;
            }
            else
            {
                SensorAttribute[channel][i].Isolate = TRAIT_BAK;
                SensorAttribute[channel][i].bSendTypeVerify = 1;
            }
            SensorAttribute[channel][i].bSendPatrol = 0;
            SensorAttribute[channel][i].bSendAskVersion = 0;
            SensorAttribute[channel][i].bSendTrait = 0;
            SensorAttribute[channel][i].Sensor.Smoke.UnprogramCount = 4;

            break;
        }
    }
    ResetStatus[channel] = 0xaa;


}



void test_bus(void)
{
    uint8 channel = 0;
    while(1)
    {   uint8 buff[100];

        channel++;
        channel %= 8;
        channel = 7;
        System.bNetMode = 2;
        buff[0] = 0x55;
        buff[1] = 0x55;
        MBusCommunionCommand(1, buff, CMD_BUSM_PATROL, channel);  //准备数据
        int k;
        for(k = 0; k < 1000000; k++);



    }
}

void test_channel(uint8 channel)
{
    while(1)
    {   uint8 buff[100];

        System.bNetMode = 2;
        buff[0] = 0x55;
        buff[1] = 0x55;
        MBusCommunionCommand(1, buff, CMD_BUSM_PATROL, channel);  //准备数据
        OS_Delay(10);



    }
}


void OpenAdjustCurrentM(uint8 channel)
{
    if(channel == 0)
        M1PORT_1();
    if(channel == 1)
        M2PORT_1();
    if(channel == 2)
        M3PORT_1();
    if(channel == 3)
        M4PORT_1();


}

void CloseAdjustCurrentM(uint8 channel)
{
    if(channel == 0)
        M1PORT_0();
    if(channel == 1)
        M2PORT_0();
    if(channel == 2)
        M3PORT_0();
    if(channel == 3)
        M4PORT_0();


}


uint16 TurnToHighCurrent(uint16 RealData)
{
    int bak;
    bak	= RealData * 24 * 25 * 25 / 540 / 47;
    if(bak >= 2)
        bak -= 2;
    else bak = 0;
    return(bak); ///3300*200/4096/235;

}
uint16 TurnToLowCurrent(uint8 channel, uint16 RealData)
{
    uint16 bak;
    //bak=(LineStatus.m_RealLowCurrent[channel] * 33 * 25 * 25 / 64 * 5) / 2057;

    if(RealData > LineStatus.m_BeginLowCurrent[channel])
        RealData -= LineStatus.m_BeginLowCurrent[channel];
    else   RealData = 0;
//    RealData++;
//    RealData++;
//    RealData++;
    bak = (RealData * 28 * 25 * 25 / 64 * 5) / 2057;
//    bak = (RealData * 28 * 25 * 25 / 64 * 5) / 1950;

    return bak;

}


void AdcToReal(uint8 channel)
{
//0.2欧姆*电流/1k*20k /3.3*4096 =读数
    //高端电流(mA) =读数*1000/4096*3.3/4/0.2 =读数*3300*5/4096/4
    //   = 读数*33*25*5/4096
    //
//0.05欧姆*电流/200*4.7k /3.3*4096 =读数
    //高端电流(mA) =读数*1000/4096*3.3 /(4.7/0.2)/0.05
    //高端电流(mA) =读数*3300/4096/(23.5)*20 =
    //   = 读数*3300*20/4096/23.5=3300*200/4096/235
    //读数/4096*3.3/（23.5）/0.05=读数*3300/4096/23.5*20

//  if(channel !=3)
//		   LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]*33*25*5/4096;
////  else LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]*33*25*5/4096*200/235;///3300*200/4096/235;
//  else
    //优化，提高精度，先乘后除
//		LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]*33*25/4096*200/47;///3300*200/4096/235;
    LineStatus.m_EndHighCurrent[channel] = TurnToHighCurrent(LineStatus.m_AveHighCurrent[channel]) * 1.12; ///3300*200/4096/235;


    //（(3.3v*(5.1k/(3300k+5.1k))+Vi*(3300k/(3300k+5.1k))）*(1+100/5.1)=运放电压 =读数/4096*3.3
    //Vi*(3300k/(3300k+5.1k))*(1+100/5.1) =读数/4096*3.3-(3.3v*(5.1k/(3300k+5.1k));
    //（Vi+0.005）*20.57 =读数/4096*3.3
    //Vi =(读数/4096*3.3)/20.57-0.005
    //0.05*I=(读数/4096*3.3	)/20.57 -0.005
    //I(mA)= （读数/4096*3.3）/20.57*20*1000 -100
    //I =（读数/4096*3300）/20.57*20-100
    //I =（（读数/4096*3300）*100）*20/2057-100
    //I =（读数*3300*100/4096-500）*20/2057-100
    //进行校准，保证上下电流一致
//    LineStatus.m_EndLowCurrent[channel] = TurnToLowCurrent(channel, LineStatus.m_AveLowCurrent[channel])
//                                          * LineStatus.m_AveAdjustHighCurrent[channel]
//                                          / LineStatus.m_AveAdjustLowCurrent[channel]	*1.14*1.13																				;


    //测试用，校准，校准参数位1
    LineStatus.m_EndLowCurrent[channel] = TurnToLowCurrent(channel, LineStatus.m_AveLowCurrent[channel])
                                          * 0.88;


    //读数/4096*3.3=电压 *(51k/(510k+51k)
    //电压(mV) =读数*3.3/4096*11*1000
    //
    LineStatus.m_EndOutVoltage[channel] = GetVoltage(channel);



}


//开机时采样多有回路的初始低端值
void		SampleLowBeginCurrent(void)
{

    int32  sum;

    for(int i = 0; i < LOOP_MAX; i++)
    {
        sum = 0;
        for(int j = 0; j < 100; j++)
        {
            for(int k = 0; k < 10000; k++);
            sum += LineStatus.m_LowCurrent[i];
        }
        sum /= 100;
#define  BEGIN_LOW_CURRENT_GATE		10
        if(sum > BEGIN_LOW_CURRENT_GATE + 10)
            sum = BEGIN_LOW_CURRENT_GATE + 10;
        if(sum < BEGIN_LOW_CURRENT_GATE - 10)
            sum = BEGIN_LOW_CURRENT_GATE - 10;

        LineStatus.m_BeginLowCurrent[i]  = sum;
    }

}


void AdjustCurrent(uint8 channel)
{
//if(channel ==3)
//	LED_ON();
    int32  OldHigh, OldLow;
//    LineStatus.m_RealOutVoltage[channel] = LineStatus.m_OutVoltage[channel]; //下降之前采集
//    LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]; //下降之前采集
//    LineStatus.m_RealLowCurrent[channel] = LineStatus.m_LowCurrent[channel]; //下降之前采集
//    AdcToReal(channel);

    OldHigh = TurnToHighCurrent(LineStatus.m_RealHighCurrent[channel]);
    OldLow  = TurnToLowCurrent(channel, LineStatus.m_RealLowCurrent[channel]);

    OpenAdjustCurrentM(channel);
    //此处不能中断，否则会烧毁电路
    for(int i = 0; i < 10000; i++)
    {

    }
    //在发数中断中有采集，在这里还必须采集，否则数据传不过去
    LineStatus.m_RealOutVoltage[channel] = LineStatus.m_OutVoltage[channel]; //下降之前采集
    LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]; //下降之前采集
    LineStatus.m_RealLowCurrent[channel] = LineStatus.m_LowCurrent[channel]; //下降之前采集
    CloseAdjustCurrentM(channel);

    uint16  AdjustHighCurrent, AdjustLowCurrent;


    AdjustHighCurrent = TurnToHighCurrent(LineStatus.m_RealHighCurrent[channel]);
    AdjustLowCurrent =  TurnToLowCurrent(channel, LineStatus.m_RealLowCurrent[channel]);


//
    if(AdjustHighCurrent > OldHigh)
    {
        LineStatus.m_AdjustHighCurrent[channel] = AdjustHighCurrent - OldHigh;
    }
    else
    {
        LineStatus.m_AdjustHighCurrent[channel] = 0;
    }

    if(	AdjustLowCurrent > OldLow)
    {
        LineStatus.m_AdjustLowCurrent[channel] = AdjustLowCurrent - OldLow;
    }
    else
    {
        LineStatus.m_AdjustLowCurrent[channel] = 0;
    }

    //进行平均校准值操作
#define  ADJUST_COUNT    16
    if(	LineStatus.m_AdjustHighCount[channel] < ADJUST_COUNT )
    {
        LineStatus.m_AdjustHighSum[channel] += LineStatus.m_AdjustHighCurrent[channel];
        LineStatus.m_AdjustHighCount[channel]++;
    }
    else
    {   //减去一个平均值，增加一个新的数据，保证不断更新
        LineStatus.m_AdjustHighSum[channel] -= LineStatus.m_AdjustHighSum[channel] / LineStatus.m_AdjustHighCount[channel];
        LineStatus.m_AdjustHighSum[channel] += LineStatus.m_AdjustHighCurrent[channel];
    }
    LineStatus.m_AveAdjustHighCurrent[channel] = (double )(LineStatus.m_AdjustHighSum[channel] * 1.0 / LineStatus.m_AdjustHighCount[channel]);
//低端电流平均
    if(	LineStatus.m_AdjustLowCount[channel] < ADJUST_COUNT )
    {
        LineStatus.m_AdjustLowSum[channel] += LineStatus.m_AdjustLowCurrent[channel];
        LineStatus.m_AdjustLowCount[channel]++;
    }
    else
    {   //减去一个平均值，增加一个新的数据，保证不断更新
        LineStatus.m_AdjustLowSum[channel] -= LineStatus.m_AdjustLowSum[channel] / LineStatus.m_AdjustLowCount[channel];
        LineStatus.m_AdjustLowSum[channel] += LineStatus.m_AdjustLowCurrent[channel];
    }
    LineStatus.m_AveAdjustLowCurrent[channel] = (double )(LineStatus.m_AdjustLowSum[channel] * 1.0 / LineStatus.m_AdjustLowCount[channel]);


//if(channel ==3)
//       LED_OFF();


}
void		CaculateLeakCurrent(uint8  channel)
{

    if(LineStatus.m_EndOutVoltage[channel] < 20000)
        return;
    //S+漏电
    if(LineStatus.m_EndHighCurrent[channel] >  LineStatus.m_EndLowCurrent[channel] + LEAK_GATE + 2)
    {
        if(Bus[channel].BusPositiveLeak == 0)
        {
            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_BUS_POSITIVE_LEAK, TYPE_BUS, ADD);
            Bus[channel].BusPositiveLeak = 1;
        }
    }
    //做一个回差
    else if(LineStatus.m_EndHighCurrent[channel] <  LineStatus.m_EndLowCurrent[channel] + LEAK_GATE - 2)
    {
        if(Bus[channel].BusPositiveLeak == 1)
        {
            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_BUS_POSITIVE_LEAK, TYPE_BUS, REDUCE);
            Bus[channel].BusPositiveLeak = 0;

        }
    }
    //S-漏电
    if(LineStatus.m_EndHighCurrent[channel] + LEAK_GATE + 2 <  LineStatus.m_EndLowCurrent[channel])
    {
        if(Bus[channel].BusNegativeLeak == 0)
        {
            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_BUS_NEGATIVE_LEAK, TYPE_BUS, ADD);
            Bus[channel].BusNegativeLeak = 1;
        }
    }
    //做一个回差
    else if(LineStatus.m_EndHighCurrent[channel] + LEAK_GATE - 2 >  LineStatus.m_EndLowCurrent[channel])
    {
        if(Bus[channel].BusNegativeLeak == 1)
        {
            NeatenAlarmInfo(channel, 0, 0, 0, ALARM_BUS_NEGATIVE_LEAK, TYPE_BUS, REDUCE);
            Bus[channel].BusNegativeLeak = 0;
        }
    }
    return;
}



void  CheckLine(uint8 channel)
{

    LineStatus.m_RealOutVoltage[channel] = LineStatus.m_OutVoltage[channel]; //下降之前采集
    LineStatus.m_RealHighCurrent[channel] = LineStatus.m_HighCurrent[channel]; //下降之前采集
    LineStatus.m_RealLowCurrent[channel] = LineStatus.m_LowCurrent[channel]; //下降之前采集

    int  sum;
//计算高侧电流平均值
    sum = 0;
    for(int i = 0; i < MAX_LINE - 1; i++)
    {
        LineStatus.m_RealHighCurrentBuff[channel][i] = LineStatus.m_RealHighCurrentBuff[channel][i + 1];
        sum += LineStatus.m_RealHighCurrentBuff[channel][i];
    }
    LineStatus.m_RealHighCurrentBuff[channel][MAX_LINE - 1] = LineStatus.m_RealHighCurrent[channel];
    sum += LineStatus.m_RealHighCurrentBuff[channel][MAX_LINE - 1];
    sum /=	MAX_LINE;
    LineStatus.m_AveHighCurrent[channel] = sum;
//计算低侧电流平均值
    sum = 0;
    for(int i = 0; i < MAX_LINE - 1; i++)
    {
        LineStatus.m_RealLowCurrentBuff[channel][i] = LineStatus.m_RealLowCurrentBuff[channel][i + 1];
        sum += LineStatus.m_RealLowCurrentBuff[channel][i];
    }
    LineStatus.m_RealLowCurrentBuff[channel][MAX_LINE - 1] = LineStatus.m_RealLowCurrent[channel];
    sum += LineStatus.m_RealLowCurrentBuff[channel][MAX_LINE - 1];
    sum /=	MAX_LINE;
    LineStatus.m_AveLowCurrent[channel] = sum;


#define  VOLTAGE_COUNT  100
    //计算电压平均值，这个电压要用于比较短路时的电压，当突然下降时，需要报警短路
    if(	LineStatus.m_OutVoltageCount[channel] < VOLTAGE_COUNT )
    {
        LineStatus.m_OutVoltageSum[channel] += LineStatus.m_RealOutVoltage[channel];
        LineStatus.m_OutVoltageCount[channel]++;
    }
    else
    {   //减去一个平均值，增加一个新的数据，保证不断更新
        LineStatus.m_OutVoltageSum[channel] -= LineStatus.m_OutVoltageSum[channel] / LineStatus.m_OutVoltageCount[channel];
        LineStatus.m_OutVoltageSum[channel] += LineStatus.m_RealOutVoltage[channel];
    }
    LineStatus.m_AveOutVoltage[channel] = (LineStatus.m_OutVoltageSum[channel]  / LineStatus.m_OutVoltageCount[channel]);




    //换算为真实电流电压
    AdcToReal(channel);



    if(LineStatus.CheckLineCount[channel]++ % 10 == 0 )
    {

        if(1)
        {
//        LED_ON();
//            AdjustCurrent(channel);

//        LED_OFF();
        }
    }
    //前面的数据无效，需要计算平均等，数据不准确
    if(LineStatus.CheckLineCount[channel] > 20)
    {
        CaculateLeakCurrent(channel);
    }

}



void  BeginSend(void)
{
    for(int i = 0; i < LOOP_MAX; i++)
    {
        if( !Bus[i].SendReady)
        {
            continue;
        }
        if( System.BroadcastRoute)//广播周期可以巡检和广播都发送
        {
            SetTimerA(i, 1);

        }
        if(!Bus[i].NeedBroadcast && !System.BroadcastRoute)
        {
            SetTimerA(i, 1);
        }
        else if(Bus[i].NeedBroadcast && !System.BroadcastRoute)
        {

        }


    }
    return;
}




//1ms中断，同步用
void IRQ019_Handler(void)
{
//	LED_ON();

    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running

    //  LED_ON();

    //必须是整的倍数才可以发送
    if(System.MsCount % SYN_PATROL_SHORT_MS != 0)
    {
        System.MsCount++;
        OS_LeaveNestableInterrupt();
        return;
    }

    uint8 step;
    step = System.MsCount / SYN_PATROL_SHORT_MS;
    step %= 6;


    if(System.IsLogin)
    {   //
        if(step == 0 )
        {   //可以发送广播和巡检

            System.BroadcastRoute =  1;
            BeginSend();
        }
        else  if(  step == 5)
        {   //只能发送巡检
            System.BroadcastRoute =  0;

            BeginSend();

        }
    }
    else
    {
        if(step == 0 || step == 3 )
        {   //可以发送广播和巡检
            System.BroadcastRoute =  1;
            BeginSend();
        }
        else  if(step == 1 || step == 4)
        {
        }
        else
        {   //只能发送巡检
            System.BroadcastRoute =  0;
            BeginSend();

        }
    }

    System.MsCount++;

    OS_LeaveNestableInterrupt();
//		LED_OFF();

}


//判断是否正好四个探测器，如果是，这四个探测器需要采集检测值
//同时保存这四个探测器的地址，以便以后运算
//必须要等待四个回路都初始化完成后才能够计算
void InitFourSensor(void)
{
    uint8 i;
    uint8 channel;
    uint8 ok = 1;
    uint8 sum = 0;

    for(channel = 0; channel < LOOP_MAX; channel ++)
    {
        if(ResetStatus[channel] != 0xaa)
            return;
    }
    //已经计算过，就不再计算
    if(System.NeedFourSensorMode == 0x55 || System.NeedFourSensorMode == 0xaa)
        return;

//计算探测器的总数
    for(channel = 0; channel < LOOP_MAX; channel ++)
    {
        for(i = 0; i < ADDR_MAX; i++)
        {
            if(SensorAttribute[channel][i].SensorType == TYPE_SMOKE)
            {
                if(sum <= MULT_SENSOR_SUM)
                {
                    System.FourSensor[sum].channel = channel;
                    System.FourSensor[sum].address = i;
                }
                else
                {
                    ok = 0;
                    break;
                }
                sum++;
            }
        }
    }
    if(sum == MULT_SENSOR_SUM && ok == 1)
    {
        System.NeedFourSensorMode = 0xaa;
        for(int i = 0; i < MULT_SENSOR_SUM; i++)
        {
            SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].bFourSensor = 1;
        }

    }
    else
    {
        //以后不再检查
        System.NeedFourSensorMode = 0x55;
    }

}

//处理四个探测器的检测值，如果同时升高，提前报警
void DealFourSensor(void)
{
    uint8 ok = 1;
    if(System.NeedFourSensorMode != 0xaa)
        return;
////		//测试数据,按照下面的测试数据可以4个探测器同时报警
//  for(int i = 0; i < MULT_SENSOR_SUM; i++)
//    {
//        SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Value1  =50;
//        SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Value2  =50;
//        SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Average =10;
//    }

    if(System.Sensitive <= 0 || System.Sensitive >= 3)
    {
        System.Sensitive = 1;
    }


    for(int i = 0; i < MULT_SENSOR_SUM; i++)
    {
        uint8 check1 =  SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Value1 ;
        uint8 check2 =  SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Value2 ;
        uint8 ave    =  SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].Sensor.Smoke.Average ;
        if(check1 >  ave   &&  check1 - ave  >= System.Sensitive * MULT_SENSOR_GATE)
        {
        }
        else
            ok = 0;
				
    }
    if(ok)
    {
        if(System.FourSensorFireBegin == 0xaa)
        {
            System.FourSensorFireBegin = Timer.SecondCount;
        }
				//持续10秒钟，都这样，才报警
        if(SecondOver(System.FourSensorFireBegin, 10) > 0)
        {


            //延时报警
            for(int i = 0; i < MULT_SENSOR_SUM; i++)
            {
                if(!SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].bFire)
                {
                    NeatenAlarmInfo(System.FourSensor[i].channel, System.FourSensor[i].address + 1, 0, 0, ALARM_FIRE, TYPE_SMOKE, ADD);    //2015
                    OS_Delay(1000);
                    SensorAttribute[System.FourSensor[i].channel][System.FourSensor[i].address].bFire = 1;
                }
            }
        }
    }
		else
		{
			
		   System.FourSensorFireBegin	=0xaa;
		}
		

}


uint8  MultAlarmCnt[LOOP_MAX] = {0};
void    CheckMultAlarm(uint8 channel)
{
    if(System.NeedFourSensorMode != 0xaa)
        return;
    if(MultAlarmCnt[channel]++ % 50 != 0 )
        return;
    for(int i = 0; i < MULT_SENSOR_SUM; i++)
    {
        if(channel == System.FourSensor[i].channel)
        {

            MBusQueryValue(System.FourSensor[i].channel, System.FourSensor[i].address + 1);
        }


    }

}
