


#include <stdio.h>
#include "Bus.h"
#include "System.h"
#include "RTOS.h"
#include "bsp.h"
extern struct BusStr   Bus[LOOP_MAX];
extern uint16 GetCurrent(uint8 channel);
extern struct data_stru SensorAttribute[LOOP_MAX][ADDR_MAX];// __attribute__ ((section ("RW_IRAM2"), zero_init));
extern  union prog_union Prog;
extern struct TimeStru RtcTimer;
extern struct TimeStr Timer;
extern void UpdataIsolateTime(uint8 addr);
extern struct tail_head_stru History;
extern void MBusCheckComFault(uint8 addr, uint8 channel);
extern void FeedWatchDog(void);

extern uint16 GetCRC(uint8 data[], uint16 len);
extern void TimerA4Enable(uint8 on);
extern void TimerA3Enable(uint8 on);
extern void MBusOutEnable(uint8 on_off, uint8 channel, uint8 mode);
extern void MBusOutput(uint8 on_off, uint8 channel, uint8 mode);
extern void MBusMatchEnable(uint8 on_off, uint8 channel);

extern void MBusCheckModuType(uint8 on_off, uint8 channel);
extern void MBusSetMatchValue(uint32 timerValue, uint8 channel);
extern void MBusClearMatchInterrupt(uint8 channel);
extern uint32 MBusReadTcValue(uint8 channel);


void NeatenNetAlarmInfo(union un_alarm_return alarm)// uint8 channel,uint8 address,uint8 sonAddr,uint8 grandsonAddr, uint8 alarmType,uint8 sensorType,uint8 add)
{
    uint16 i;
//	union
//    {
//        struct
//        {
//			uint32 Year:6;
//			uint32 Month:4;
//			uint32 Day:5;
//			uint32 Hour:5;
//			uint32 Minute:6;
//			uint32 Second:6;
//        }Stru;
//        uint8 Buff[4];
//    }time;
//    OS_EnterNestableInterrupt();
    OS_EnterRegion();//20230424
    if(System.AlarmTail >= ALARM_BUFF_MAX)
    {
        System.AlarmTail = 0;
    }
    for(i = 0; i < 10; i++)
    {
        System.AlarmBuff[System.AlarmTail].Array[i] = alarm.Array[i];
    }

    if(++System.AlarmTail >= ALARM_BUFF_MAX)
    {
        System.AlarmTail = 0;
    }
//    OS_LeaveNestableInterrupt();
    OS_LeaveRegion();//20230424
}

void NetSetBuffStart(uint8 channel)
{
    Bus[channel].Verify = 0;
    Bus[channel].BuffCnt = 0;
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}
// ********************************************************************
// *  函数名：      SetZnSendBuff
// *  创建日期：    2014年11月25日
// *  创建人：      黄岭
// *  函数功能：    设置1位要发送的数据
// *  修改日期：    2014年12月10日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetSetBuffBit(uint8 i, uint8 channel)
{
    i &= 0x03;
    if(i == 0)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = NET_SEND0_WIDTH;
    }
    else if(i == 1)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = NET_SEND1_WIDTH;
    }
    else if(i == 2)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = NET_SEND2_WIDTH;
    }
    else if(i == 3)
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = NET_SEND3_WIDTH;
    }
    else
    {
        Bus[channel].SendBuff[Bus[channel].BuffCnt++] = NET_SEND0_WIDTH;
    }
    Bus[channel].SendBuff[Bus[channel].BuffCnt++] = MBUS_INTERVAL_WIDTH;
    return;
}



// ********************************************************************
// *  函数名：      SetZnBuffByte
// *  创建日期：    2014年11月18日
// *  创建人：      黄岭
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2014年11月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetSetBuffByte(uint8 byte, uint8 channel)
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
        NetSetBuffBit( byte & 0x03, channel); //20211111
    }
    return;
}



// ********************************************************************
// *  函数名：      MBusSetBuffCmd
// *  创建日期：    2021年10月18日
// *  创建人：      黄岭
// *  函数功能：    设置一个字节要发送的数据
// *  修改日期：    2021年10月18日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetSetBuffCmd(uint8 cmd, uint8 channel)
{
    uint8 i;
    uint16 bak;
    uint8 verify = 0;
    cmd <<= 2;
    Bus[channel].Verify += cmd;
    bak = cmd;
    bak &= 0xff;
    for(i = 0; i < 3; i++)
    {
        bak = bak << 2;
        cmd = bak / 256; //0xff;
        NetSetBuffBit( cmd & 0x03, channel);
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
    NetSetBuffBit( (Bus[channel].Verify & 0x03), channel);
    return;
}
// ********************************************************************
// *  函数名：      SetBroadcastCmd
// *  创建日期：    2014年11月25日
// *  创建人：      黄岭
// *  函数功能：    设置要发送的命令数据
// *  修改日期：    2017年09月20日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************

void NetSetBusCommand(uint8 address, uint8 buff[], uint8 cmd, uint8 channel)
{
    uint8 i;
//    union
//    {
//        uint8 byte[4];
//        struct
//        {
//            uint32 ActBit:4; //2bit verify
//            uint32 ActType:4;
//            uint32 Channel:8;  //????
//            uint32 Address:8;
//			uint32 SubAddr:8;
//        }stru;
//    }con;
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

    NetSetBuffStart(channel);       //add start
    switch(cmd)
    {
    case CMD_BUSM_PATROL:
        NetSetBuffByte(address, channel);
        break;
    case CMD_BUSM_RETURN_VALUE1:
        NetSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE2:

        NetSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE3:
        NetSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 12;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_VALUE4:
        NetSetBuffByte(address, channel);
        Bus[channel].BroadcastTotal = 16;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_MEMORY:
        NetSetBuffByte(address, channel);
        NetSetBuffByte(buff[0], channel);
        Bus[channel].BroadcastTotal = 8 * (buff[0] >> 6);
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_SET_VALUE:                     //need broadcast ?
    case CMD_BUSM_SET_LED:
        NetSetBuffByte(address, channel);
        NetSetBuffByte(buff[0], channel);
        for(i = 0; i < (buff[0] >> 6); i++)
        {
            NetSetBuffByte(buff[1 + i], channel);
        }
        break;
    case CMD_BUSM_CONTROL:
        NetSetBuffByte(address, channel);
        i = buff[0] & 0x0f;
        NetSetBuffByte(i + ((~i) << 4), channel);
//			for(i = 0;i < 4;i++)
//			{
//				NetSetBuffByte(con.byte[i],channel);
//			}
        Bus[channel].ValidVerify = 1;
        Bus[channel].ValidBuff[0] = buff[0] & 0x0f;
        Bus[channel].BroadcastTotal = 4;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_LINKAGE://20201217 add
        NetSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            NetSetBuffByte(buff[i], channel);
        }
        Bus[channel].ValidVerify = 1;
//            con.byte[0] = buff[0];
//            con.byte[1] = buff[1];
        Bus[channel].ValidBuff[0] = GetCRC(buff, 4) % 256; //(con.stru.ActBit << 3) + (con.stru.ActType << 1) + ((con.stru.ActType + con.stru.ActBit)&1);
        Bus[channel].BroadcastTotal = 8;//20211028
        Bus[channel].NeedBroadcast = 1;
        break;

    case CMD_BUSM_SEND_TIME:
        NetSetBuffByte(address, channel);
        for(i = 0; i < 4; i++)
        {
            NetSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_SET_PROG:  //20201031
        NetSetBuffByte(address, channel);
        for(i = 0; i < 10; i++) //20220518 9->10
        {
            NetSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_SEND_ALARM:  //20201031
        NetSetBuffByte(address, channel);
        for(i = 0; i < 14; i++)
        {
            NetSetBuffByte(buff[i], channel);
        }
        Bus[channel].ValidBuff[0] = GetCRC(buff, 14) % 256; //(con.stru.ActBit << 3) + (con.stru.ActType << 1) + ((con.stru.ActType + con.stru.ActBit)&1);
        Bus[channel].BroadcastTotal = 8;//20211028
        Bus[channel].NeedBroadcast = 1;
        Bus[channel].ValidVerify = 1;
        break;
    case CMD_BUSM_QUERY_HISTORY:   //20210405
        Bus[channel].BroadcastCnt = 0;
        Bus[channel].BroadcastTotal = 32;
        Bus[channel].NeedBroadcast = 1;
        NetSetBuffByte(address, channel);
        for(i = 0; i < 2; i++)
        {
            NetSetBuffByte(buff[i], channel);
        }
        break;
    case CMD_BUSM_QUERY_ALARM:
        Bus[channel].BroadcastTotal = 8;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_ALARM:
        NetSetBuffByte(address, channel); //20211112
        NetSetBuffByte(buff[0], channel);
        Bus[channel].BroadcastCnt = 0;
        Bus[channel].BroadcastTotal = 32;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_RETURN_PROG:
        NetSetBuffByte(address, channel); //20220330
        NetSetBuffByte(buff[0], channel);
        NetSetBuffByte(buff[1], channel);
        Bus[channel].BroadcastCnt = 0;
        Bus[channel].BroadcastTotal = 32;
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
        for(i = 0; i < 4; i++)
        {
            NetSetBuffByte(buff[i], channel);
        }
        Bus[channel].BroadcastTotal = 24;
        Bus[channel].NeedBroadcast = 1;
        break;
    case CMD_BUSM_LEARN:
    case CMD_BUSM_INFORM_LOGIN:
    case CMD_BUSM_RESET:
    case CMD_BUSM_MUTE:
        ;
    case CMD_BUSM_CLEAR_ALARM:
        break;

    case CMD_BUSM_ADJUST:
    case CMD_BUSM_INTERVAL:
        i = buff[0] & 0x0f;
        NetSetBuffByte(i + ((~i) << 4), channel);
        break;
    case CMD_BUSM_SET_ADDRESS:
        if(System.Brand == BRAND_SC)   //20210907
        {
            buff[5] = buff[6];  //20210913
            for(i = 0; i < 6; i++)
            {
                NetSetBuffByte(buff[i], channel);
            }
        }
        else
        {
            for(i = 0; i < 7; i++)
            {
                NetSetBuffByte(buff[i], channel);
            }
        }
//			for(i = 0;i < 7;i++)
//			{
//				NetSetBuffByte(buff[i],channel);
//			}
        Bus[channel].ValidBuff[0] = buff[6];
        Bus[channel].ValidVerify = 1;
        Bus[channel].NeedBroadcast = 1;
        Bus[channel].BroadcastTotal = 8;
        break;
    default:
        NetSetBuffByte(address, channel);
        cmd = CMD_BUSM_PATROL;
        break;
    }
    NetSetBuffCmd(cmd, channel);
    Bus[channel].SendLength = Bus[channel].BuffCnt + 1;
}
uint8 errcnt;
// ********************************************************************
// *  函数名：      CommunionData
// *  创建日期：    2014年11月21日
// *  创建人：      黄岭
// *  函数功能：    交互数据
// *  修改日期：    2014年11月21日
// *  输入参数：    unit8
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetCommunionData(uint8 channel)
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
//				OpenTimer(channel);
        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);
        Bus[channel].ReceiveOk = 0;
        Bus[channel].BroadcastRecCnt = 0;
        Bus[channel].RecArrayCnt = 0;//20190221
        Bus[channel].Gate = 0;//20232111
        Bus[channel].RecPlus = 0;
        Bus[channel].RecPatrolOk = 0;//20210106
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventReceiveOk, 3))
        {
            MBusOutEnable(ON, channel, System.bNetMode); //20190228
            MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20190228
            if(Bus[channel].ReceiveOk == 0)
            {
                if((Bus[channel].BroadcastCnt == Bus[channel].BroadcastTotal) && (Bus[channel].RecPlus >= 0x55))
                {
//					if(Bus[channel].BroadcastCnt > 13)
//					{
//						errcnt ++;
//					}
                    Bus[channel].RecPlus = 0;		//20220505  bug last plus err
                }
                else
                {
                    Bus[channel].BroadcastErr = 1;
                    return ;
                }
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
//            OS_EnterInterrupt(); // Inform embOS that interrupt code is running
//			OS_EnterNestableInterrupt();
            OS_EnterRegion();//20230424
            timerValue = MBusReadTcValue(channel);//      //读计数值
//            timerValue += US_500;                          // 20150505  极限为输出100
            timerValue += US_176;                          // 20190604 拉长时间1.1MS，让没有登录上的重头开始
            MBusSetMatchValue(timerValue, channel); //设置匹配值
            Bus[channel].SendBuff[0] = timerValue + MBUS_INTERVAL_WIDTH;
            if(plus)
            {
                Bus[channel].SendBuff[1] = timerValue + NET_BROADCAST1_WIDTH;    //设置发送的数据
            }
            else
            {
                Bus[channel].SendBuff[1] = timerValue + NET_BROADCAST0_WIDTH;    //设置发送的数据
            }
            Bus[channel].SendBuff[2] = Bus[channel].SendBuff[1] + MBUS_INTERVAL_WIDTH;
            Bus[channel].SendBuff[3] = Bus[channel].SendBuff[2] + 128;//US_176;      //设置500US脉冲,极限320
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
            MBusClearMatchInterrupt(channel);
            if(1 == OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 3))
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

void NetDowithReceiveData(uint8 channel)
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
#define CHANNEL_CONTROLLER       31// 30
uint8 CheckNetShort(uint8 channel)
{
    uint16 current;
    union un_alarm_return alarm;
    if(Bus[channel].IsShort)
    {
        Bus[channel].IsShort = 0;
        if(Bus[channel].LoopShort == 0)
        {
            Bus[channel].LoopShort = 1;

            alarm.Stru.Controller = 0;
            alarm.Stru.Channel = System.BusAddress * 2 + channel;
            alarm.Stru.Address = 0;
            alarm.Stru.SonAddr = 0;
            alarm.Stru.SensorType = TYPE_NET;
            alarm.Stru.AlarmType = ALARM_SHORT;
            alarm.Stru.Month = System.Time.Stru.Month;
            alarm.Stru.Minute = System.Time.Stru.Minute;
            alarm.Stru.Second = System.Time.Stru.Second;
            alarm.Stru.Hour = System.Time.Stru.Hour;
            alarm.Stru.Day = System.Time.Stru.Day;
            NeatenNetAlarmInfo(alarm);
//                NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,1);
        }
        MBusOutEnable(ON, channel, System.bNetMode);
        MBusOutput(MBUS_LOW, channel, System.bNetMode);
        OS_Delay(1000);
        Bus[channel].ShortCnt = 0;
        MBusOutEnable(ON, channel, System.bNetMode);
        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
        OS_Delay(20);
        if(Bus[channel].IsShort)
        {
            Bus[channel].ShortCnt = 0;
            return 1;
        }
        else
        {
            return 0;
        }
//			current = GetCurrent(channel);
//			if(current < 3000)//short
//			{
//				if(Bus[channel].ShortCnt > 0)
//				{
//					Bus[channel].ShortCnt--;
//				}
//				else
//				{
//					Bus[channel].IsShort = 0;
//				}
//			}
//            return 1;
    }
    else
    {
//        current = GetCurrent(channel);
        if(Bus[channel].LoopErrCnt >= 1000)
        {
            if(current > 300)//380
            {
                if(current > 4000)
                {
                    Bus[channel].OverLoadCnt = 4;
                }
                else if(current > 3000)
                {
                    Bus[channel].OverLoadCnt += 3;
                }
                else if(current > 2000)
                {
                    Bus[channel].OverLoadCnt += 2;
                }
                if(Bus[channel].OverLoadCnt++ >= 5)
                {
                    if(Bus[channel].LoopShort == 0)
                    {
                        Bus[channel].LoopShort = 1;
//							NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,1);

                        alarm.Stru.Controller = 0;
                        alarm.Stru.Channel =  System.BusAddress * 2 + channel;
                        alarm.Stru.Address = 0;
                        alarm.Stru.SonAddr = 0;
                        alarm.Stru.SensorType = TYPE_NET;
                        alarm.Stru.AlarmType = ALARM_SHORT;
                        alarm.Stru.Month = System.Time.Stru.Month;
                        alarm.Stru.Minute = System.Time.Stru.Minute;
                        alarm.Stru.Second = System.Time.Stru.Second;
                        alarm.Stru.Hour = System.Time.Stru.Hour;
                        alarm.Stru.Day = System.Time.Stru.Day;
                        NeatenNetAlarmInfo(alarm);
                    }
                    Bus[channel].OverLoadCnt = 6;
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(2000);
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
                    OS_Delay(10);
//						current = GetCurrent(channel);
//						if(current < 500)//20211003
//						{
                    return 0;
//						}
//						else
//						{
//							return 1;
//						}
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
//						NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,0);
                    alarm.Stru.Controller = 0;
                    alarm.Stru.Channel =  System.BusAddress * 2 + channel;
                    alarm.Stru.Address = 0;
                    alarm.Stru.SonAddr = 0;
                    alarm.Stru.SensorType = TYPE_NET;
                    alarm.Stru.AlarmType = ALARM_SHORT | 0x80;
                    alarm.Stru.Month = System.Time.Stru.Month;
                    alarm.Stru.Minute = System.Time.Stru.Minute;
                    alarm.Stru.Second = System.Time.Stru.Second;
                    alarm.Stru.Hour = System.Time.Stru.Hour;
                    alarm.Stru.Day = System.Time.Stru.Day;
                    NeatenNetAlarmInfo(alarm);
                }
            }

        }
        else
        {
            if(current > 1000)
            {
                if(current > 3000)
                {
                    Bus[channel].OverLoadCnt += 4;
                }
                else if(current > 3000)
                {
                    Bus[channel].OverLoadCnt += 3;
                }
                else if(current > 1000)
                {
                    Bus[channel].OverLoadCnt += 2;
                }

                if(Bus[channel].OverLoadCnt++ >= 6)
                {
                    if(Bus[channel].LoopShort == 0)
                    {
                        Bus[channel].LoopShort = 1;
//							NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,1);

                        alarm.Stru.Controller = 0;
                        alarm.Stru.Channel = System.BusAddress * 2 + channel;
                        alarm.Stru.Address = 0;
                        alarm.Stru.SonAddr = 0;
                        alarm.Stru.SensorType = TYPE_NET;
                        alarm.Stru.AlarmType = ALARM_SHORT;
                        alarm.Stru.Month = System.Time.Stru.Month;
                        alarm.Stru.Minute = System.Time.Stru.Minute;
                        alarm.Stru.Second = System.Time.Stru.Second;
                        alarm.Stru.Hour = System.Time.Stru.Hour;
                        alarm.Stru.Day = System.Time.Stru.Day;
                        NeatenNetAlarmInfo(alarm);
                    }
                    Bus[channel].OverLoadCnt = 7;
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(2000);
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
                    OS_Delay(10);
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
                    if(Bus[channel].LoopShort)
                    {
                        Bus[channel].LoopShort = 0;
//							NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,0);

                        alarm.Stru.Controller = 0;
                        alarm.Stru.Channel =  System.BusAddress * 2 + channel;
                        alarm.Stru.Address =  0;
                        alarm.Stru.SonAddr = 0;
                        alarm.Stru.SensorType = TYPE_NET;
                        alarm.Stru.AlarmType = ALARM_SHORT + 0x80;
                        alarm.Stru.Month = System.Time.Stru.Month;
                        alarm.Stru.Minute = System.Time.Stru.Minute;
                        alarm.Stru.Second = System.Time.Stru.Second;
                        alarm.Stru.Hour = System.Time.Stru.Hour;
                        alarm.Stru.Day = System.Time.Stru.Day;
                        NeatenNetAlarmInfo(alarm);
                    }
                }
            }
        }
        if(current < 1000)//short
        {
            if(Bus[channel].ShortCnt > 0)
            {
                Bus[channel].ShortCnt--;
            }
            else
            {
                Bus[channel].IsShort = 0;
                if(Bus[channel].LoopShort)
                {
                    Bus[channel].ShortCnt = 0;//20101021
                    Bus[channel].LoopShort = 0;
                    Bus[channel].OverLoadCnt = 0;
//						NeatenAlarmInfo(channel,(System.BusAddress - 1)*2 + channel + 1,0,0,ALARM_SHORT,TYPE_BUS,0);

                    alarm.Stru.Controller = 0;
                    alarm.Stru.Channel =  System.BusAddress * 2 + channel;
                    alarm.Stru.Address = 0;
                    alarm.Stru.SonAddr = 0;
                    alarm.Stru.SensorType = TYPE_NET;
                    alarm.Stru.AlarmType = ALARM_SHORT + 0x80;
                    alarm.Stru.Month = System.Time.Stru.Month;
                    alarm.Stru.Minute = System.Time.Stru.Minute;
                    alarm.Stru.Second = System.Time.Stru.Second;
                    alarm.Stru.Hour = System.Time.Stru.Hour;
                    alarm.Stru.Day = System.Time.Stru.Day;
                    NeatenNetAlarmInfo(alarm);
                }
            }
        }
        return 0;
    }
//    }
}

void NetPrepareData(uint8 addr, uint8 channel);
//extern   uint8 CheckBusShort(uint8 channel);
// ********************************************************************
// *  函数名：      BusCommunionCommand
// *  创建日期：    2014年11月20日
// *  创建人：      黄岭
// *  函数功能：    总线交互,发送命令和接收数据
// *  修改日期：    2014年11月20日
// *  输入参数类型：unit8 uint8 uint8  地址 命令 通道
// *  输出参数类型：无
// *  返回信息：    无
// ********************************************************************
void NetCommunionCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel)
{
    uint16 i;
    uint32 tcValue;
//    CheckBusShort(channel);
    if(CheckNetShort(channel))//20211103
    {
        Bus[channel].BroadcastErr = 2;
        return;
    }
    if(cmd == CMD_BUSM_NULL)
    {
        NetPrepareData(addr, channel);
    }
    else
    {
        NetSetBusCommand(addr, buff, cmd, channel); //指定命令
    }
    Bus[channel].SendCount = 0;
    Bus[channel].SendOk = 0;
    Bus[channel].BroadcastRecCnt = 0;
    Bus[channel].ReceiveCount = 0;
    Bus[channel].RecArrayCnt = 0;//20190221
    Bus[channel].Gate = 0;//20232111
    Bus[channel].RecPatrolOk = 0;//20201223
    for(i = 0; i < MBUS_RECEIVE_LENGTH; i++)
    {
        Bus[channel].ReceiveBuff[i] = 0;
    }
    MBusOutEnable(ON, channel, System.bNetMode);
    MBusOutput(MBUS_HIGH, channel, System.bNetMode);
//    OS_EnterNestableInterrupt(); // Inform embOS that interrupt code is running
    OS_EnterRegion();//20230424
    tcValue = MBusReadTcValue(channel);//LPC_TIM0->TC;   read current tc value
    Bus[channel].SendBuff[0] += MBUS_BEGIN_CCAPL + tcValue;//20141125
    for(i = 1; i < Bus[channel].SendLength; i++)
    {
        Bus[channel].SendBuff[i] += Bus[channel].SendBuff[i - 1];
    }
    Bus[channel].SendBuff[i - 1] = Bus[channel].SendBuff[i - 2] + US_600;   //stop bit
    Bus[channel].SendBuff[i] = Bus[channel].SendBuff[i - 1];
    MBusSetMatchValue(MBUS_BEGIN_CCAPL + tcValue, channel);
//    MBusOutput(MBUS_TURN, channel, System.bNetMode);
    MBusClearMatchInterrupt(channel);
    MBusMatchEnable(ON, channel);                     //
//    OS_LeaveNestableInterrupt();
    OS_LeaveRegion();//20230424
    OS_EVENT_Reset(&Bus[channel].EventSendOk);
    if(Bus[channel].NeedBroadcast)
    {
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 120))
        {
            NetCommunionData(channel);
        }
//        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);
        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
        MBusOutEnable(ON, channel, System.bNetMode);
        return;
    }
    else
    {
        OS_EVENT_WaitTimed(&Bus[channel].EventSendOk, 120); //13ms
        OS_EVENT_Reset(&Bus[channel].EventSendOk);
        OS_EVENT_Reset(&Bus[channel].EventReceiveOk);
        Bus[channel].ReceiveOk = 0;
        if(0 == OS_EVENT_WaitTimed(&Bus[channel].EventReceiveOk, 2))
        {
					  
            NetDowithReceiveData(channel);
        }
        MBusOutput(MBUS_HIGH, channel, System.bNetMode);
        MBusOutEnable(ON, channel, System.bNetMode);
    }
}


uint8 NetControlModuleByAddress(uint8 channel, uint8 addr, uint8 dat)
{
    uint8 buff[10];
//    OS_Delay(3);
    if(channel >=LOOP_MAX)
    {
        return NOK;
    }
    Bus[channel].ValidVerify = 1;
    Bus[channel].ValidBuff[0] = dat & 0x0f;
    buff[0] = dat;
    NetCommunionCommand(addr, buff, CMD_BUSM_CONTROL, channel);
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

uint8 NetControlUnit(uint8 channel, uint8 addr, uint8 dat[4]) //20201217 add linkage net
{
    uint8 i;
//    union
//    {
//        uint8 byte[4];
//        struct
//        {
//            uint32 ActBit:4; //2bit verify
//            uint32 ActType:4;
//            uint32 Channel:8;  //????
//            uint32 Address:8;
//			uint32 SubAddr:8;
//        }stru;
//    }con;
    uint8 buff[10];
    OS_Delay(8);
    if(channel >=LOOP_MAX)
    {
        return NOK;
    }
    for(i = 0; i < 4; i++)
    {
        buff[i] = dat[i];
    }
    NetCommunionCommand(addr, buff, CMD_BUSM_LINKAGE, channel);
    if(!Bus[channel].BroadcastErr)                       //如果成功
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}



void NetPrepareData(uint8 addr, uint8 channel)
{
    uint8 buff[10];
//    uint8 i;
    if(addr == 0)
    {
        NetSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);    //巡检
        return ;
    }
    else
    {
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
        else
        {
            switch(SensorAttribute[channel][addr - 1].SensorType)
            {
            case TYPE_NO:     //没有探测器
                Bus[channel].State = MBUS_SEND_TYPE_CHECK;
                break;
            case TYPE_BUS_GATEWAY://20190529
            case TYPE_PRESS_GATEWAY:
            case TYPE_EPS:
                if(SensorAttribute[channel][addr - 1].bSendGate8)
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
                }
                else if(SensorAttribute[channel][addr - 1].bSendGate16L)
                {
                    Bus[channel].State = MBUS_SEND_GATE16L;
    								Bus[channel].Gate16 = SensorAttribute[channel][addr - 1].Sensor.Power.Gate16L; 
									  
                }
                else if(SensorAttribute[channel][addr - 1].bSendGate16)
                {
                    Bus[channel].State = MBUS_SEND_GATE16;
    								Bus[channel].Gate16 = SensorAttribute[channel][addr - 1].Sensor.Power.Gate16; 
                }
                else
                {
                    Bus[channel].State  = MBUS_SEND_PATROL;
                }
                break;
            case TYPE_CONTROLLER://20190529
                if(SensorAttribute[channel][addr - 1].bSendGate8)
                {
                    Bus[channel].State = MBUS_SEND_GATE8;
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
            NetSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_ASK_VERSION:
            buff[0] = (1 << 6) | RET_VERSION;
            NetSetBusCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
            break;
        case MBUS_SEND_TRAIT:
            buff[0] = (1 << 6) | SET_VALUE_TRAIT;
            buff[1] = SensorAttribute[channel][addr - 1].Trait;
            NetSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;
        case MBUS_SEND_GATE8:   //8bit
            buff[0] = (1 << 6) | SET_VALUE_GATE8;
            buff[1] = SensorAttribute[channel][addr - 1].Gate8;
            NetSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;
        case MBUS_SEND_GATE16:   //16bit
            buff[0] = (2 << 6) | SET_VALUE_GATE16;
            buff[1] = Bus[channel].Gate16 % 256;
            buff[2] = Bus[channel].Gate16 / 256;
            NetSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;

        case MBUS_SEND_GATE16L:   //16bit
            buff[0] = (2 << 6) | SET_VALUE_GATE16L;
            buff[1] = Bus[channel].Gate16 % 256;
            buff[2] = Bus[channel].Gate16 / 256;
            NetSetBusCommand(addr, buff, CMD_BUSM_SET_VALUE, channel);
            break;

        case MBUS_SEND_PATROL:
            NetSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);
            break;
        case MBUS_SEND_CONTROL:
            buff[0] = SensorAttribute[channel][addr - 1].Sensor.Module.ControlByte;
            NetSetBusCommand(addr, buff, CMD_BUSM_CONTROL, channel);
            break;
        case MBUS_SEND_TIME:
            buff[0] = System.Time.Buff[0];
            buff[1] = System.Time.Buff[1];
            buff[2] = System.Time.Buff[2];
            buff[3] = System.Time.Buff[3];
            NetSetBusCommand(addr, buff, CMD_BUSM_SEND_TIME, channel);
            break;
        default:
            NetSetBusCommand(addr, buff, CMD_BUSM_PATROL, channel);
            break;
        }
    }
}



extern struct type_stru const EpsSensorMapBuff[];

void NetManageSensorInfo(uint8 addr, uint8 channel)
{
    uint8 type;
    uint8 buff[8];
    uint8 i;
//    union
//    {
//        struct
//        {
//            uint16 AlarmType:5;
//            uint16 SensorType:5;
//            uint16 SubAddr:6;
//        }Str;
//        uint16 Status;
//    }gateway;
//
//    union
//    {
//        struct
//        {
//            uint16 AlarmType:5;
//            uint16 SensorType:3;
//            uint16 Addr:8;
//        }Str;
//        uint16 Status;
//    }eps;
    union
    {
        struct
        {
            uint32 AlarmType: 8;
            uint32 SensorType: 5;
            uint32 Channel: 3;
            uint32 Address: 8; //0-1 -128
            uint32 DeviceType: 8;  ////照明灯: 低4位的瓦数等级,高四位第二类型，楼层，距离,可变字代号，指示牌第二类型
//			uint32 Null:8;
        } Str;
        uint8 Status[4];
    } eps;
    union un_alarm_return alarm;
//
//    uint8 alarmType;
//    uint8 sensorType;
//    uint8 status = 0;
    if(SensorAttribute[channel][addr - 1].bTypeError)
    {
        return;
    }
    type = SensorAttribute[channel][addr - 1].SensorType;
    switch(type)
    {
//        case TYPE_BUS_GATEWAY:
////        case TYPE_EPS:
//            if(Bus[channel].PulseWidth == 0)
//            {
//                return ;
//            }
//            OS_Delay(8);
//            NetCommunionCommand(addr,buff,CMD_BUSM_RETURN_VALUE4,channel);
//            if(!Bus[channel].BroadcastErr)
//            {
//                gateway.Status = Bus[channel].ReceiveBuff[0]*256 + Bus[channel].ReceiveBuff[1];
//                if(gateway.Status)
//                {
//                    if(gateway.Str.SubAddr == 0)//20190110 add
//                    {
//                        alarmType = gateway.Str.AlarmType&0x0f;
//                        if(alarmType == 1)
//                        {
//                            alarmType = ALARM_AC_FAULT;
//                            sensorType = TYPE_CONTROLLER;
//                        }
//                        else if(alarmType == 2)
//                        {
//                            alarmType = ALARM_BATTERY_FAULT;
//                            sensorType = TYPE_CONTROLLER;
//                        }
//                        else if(alarmType == 3)
//                        {
//                            alarmType = ALARM_COM_FAULT;
//                            sensorType = TYPE_NET;
//                        }
//                        else if(alarmType == 4)
//                        {
//                            alarmType = ALARM_BUS_FAULT;
//                            sensorType = TYPE_BUS;
//                        }
//                        else
//                        {
//                            alarmType = 0;
//                            sensorType = 0;
//                            return ;
//                        }
//                        if(gateway.Str.AlarmType&0x10)
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,REDUCE);
//                        }
//                        else
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,ADD);
//                        }
//                    }
//                    else
//                    {
//                        if(gateway.Str.AlarmType&0x10)
//                        {
//                            gateway.Str.AlarmType &= 0x0f;
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,gateway.Str.AlarmType,gateway.Str.SensorType,REDUCE);
//                        }
//                        else
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,gateway.Str.AlarmType,gateway.Str.SensorType,ADD);
//                        }
//                    }
//                }
//            }
//            break;
//        case TYPE_PRESS_GATEWAY:  //20191118 add
//            if(Bus[channel].PulseWidth == 0)
//            {
//                return ;
//            }
//            OS_Delay(8);
//            NetCommunionCommand(addr,buff,CMD_BUSM_RETURN_VALUE4,channel);
//            if(!Bus[channel].BroadcastErr)
//            {
//                alarm.Array[0] = Bus[channel].ReceiveBuff[0];
//				alarm.Array[1] = Bus[channel].ReceiveBuff[1];
//				alarm.Array[2] = Bus[channel].ReceiveBuff[2];
//				alarm.Array[3] = Bus[channel].ReceiveBuff[3];
//                if(gateway.Status)
//                {
//                    if(gateway.Str.SubAddr == 0)//20190110 add
//                    {
//                        alarmType = gateway.Str.AlarmType&0x0f;
//                        if(alarmType == 1)
//                        {
//                            alarmType = ALARM_INPUT_LINE_FAULT;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 2)
//                        {
//                            alarmType = ALARM_OUTPUT_LINE_FAULT;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 3)
//                        {
//                            alarmType = ALARM_INPUT_LINE_FAULT;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 4)
//                        {
//                            alarmType = ALARM_OUTPUT_LINE_FAULT;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 5)
//                        {
//                            alarmType = ALARM_ACT;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 6)
//                        {
//                            alarmType = ALARM_FEEDBACK;
//                            sensorType = TYPE_PRESS_GATEWAY;
//                        }
//                        else if(alarmType == 7)
//                        {
//                            alarmType = ALARM_SHORT;
//                            sensorType = TYPE_BUS;
//                        }
//                        else
//                        {
//                            alarmType = 0;
//                            sensorType = 0;
//                            return ;
//                        }
//                        if(gateway.Str.AlarmType&0x10)
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,REDUCE);
//                        }
//                        else
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,ADD);
//                        }
//                    }
//                    else
//                    {
//                        sensorType = TYPE_PRESSURE;
//                        alarmType = gateway.Str.AlarmType&0x0f;
//                        if(alarmType == 1)
//                        {
//                            alarmType = ALARM_AIR_PRESSURE;
//                            sensorType = TYPE_PRESSURE;
//                        }
//                        if(gateway.Str.AlarmType&0x10)
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,REDUCE);
//                        }
//                        else
//                        {
//                            NeatenAlarmInfo(channel,addr,gateway.Str.SubAddr,0,alarmType,sensorType,ADD);
//                        }
//                    }
//                }
//            }
//            break;
//		////
    case TYPE_EPS:	//20211223
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        for(i = 0; i < 5; i++)
        {
            OS_Delay(3);
            buff[0] = 0x10;
            NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_ALARM, channel);
            if(!Bus[channel].BroadcastErr)
            {
                eps.Status[0] = Bus[channel].ReceiveBuff[0];
                eps.Status[1] = Bus[channel].ReceiveBuff[1];
                eps.Status[2] = Bus[channel].ReceiveBuff[2];
                eps.Status[3] = Bus[channel].ReceiveBuff[3];
                alarm.Stru.SensorType = EpsSensorMapBuff[eps.Str.SensorType % 11].Type;
                alarm.Stru.AlarmType = eps.Str.AlarmType;
                alarm.Stru.Controller = addr;
                alarm.Stru.Channel = eps.Str.Channel;
                alarm.Stru.Address = eps.Str.Address;
                alarm.Stru.SonAddr = 0;
                alarm.Stru.Status = eps.Str.DeviceType;
//					alarm.Stru.Status = channel;
                alarm.Stru.Month = System.Time.Stru.Month;
                alarm.Stru.Minute = System.Time.Stru.Minute;
                alarm.Stru.Second = System.Time.Stru.Second;
                alarm.Stru.Hour = System.Time.Stru.Hour;
                alarm.Stru.Day = System.Time.Stru.Day;
                NeatenNetAlarmInfo(alarm);
                if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != ALARM_ACT) && (alarm.Stru.AlarmType != ALARM_FEEDBACK) && (alarm.Stru.AlarmType != ALARM_SUPERVISE))
                {
                    break;
                }
            }
        }
        break;
    case TYPE_CONTROLLER:
        if(Bus[channel].PulseWidth == 0)
        {
            return ;
        }
        for(i = 0; i < 5; i++)
        {
            OS_Delay(5);
            buff[0] = 0;
            NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_ALARM, channel);
            if(!Bus[channel].BroadcastErr)
            {
                alarm.Array[0] = Bus[channel].ReceiveBuff[0];
                alarm.Array[1] = Bus[channel].ReceiveBuff[1];
                alarm.Array[2] = Bus[channel].ReceiveBuff[2];
                alarm.Array[3] = Bus[channel].ReceiveBuff[3];
                OS_Delay(5);
                buff[0] = 0x10 + 1;                                               //结束
                NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_ALARM, channel);
                if(!Bus[channel].BroadcastErr)
                {
                    alarm.Array[4] = Bus[channel].ReceiveBuff[0];
                    alarm.Array[5] = Bus[channel].ReceiveBuff[1];
                    alarm.Array[6] = Bus[channel].ReceiveBuff[2];
                    alarm.Array[7] = Bus[channel].ReceiveBuff[3];
                    alarm.Stru.Controller = addr;
                    alarm.Stru.Status = channel;
//						if(type == TYPE_EPS)
//						{
//							alarm.Stru.Month = System.Time.Stru.Month;
//							alarm.Stru.Minute = System.Time.Stru.Minute;
//							alarm.Stru.Second = System.Time.Stru.Second;
//							alarm.Stru.Hour = System.Time.Stru.Hour;
//							alarm.Stru.Day = System.Time.Stru.Day;
//						}
                    NeatenNetAlarmInfo(alarm);
                    if((alarm.Stru.AlarmType != ALARM_FIRE) && (alarm.Stru.AlarmType != ALARM_ACT) && (alarm.Stru.AlarmType != ALARM_FEEDBACK) && (alarm.Stru.AlarmType != ALARM_SUPERVISE))
                    {
                        break;
                    }
                }
                else
                {
                    alarm.Array[0] = 0;
                    break;//20211120
                }
            }
            else
            {
                alarm.Array[0] = 0;
                break;
            }
        }
        break;
    default:
        break;
    }

    return;
}


void NetCheckComFault(uint8 addr, uint8 channel)
{
    union un_alarm_return alarm;
    if(Bus[channel].BroadcastErr)                              //没有返回
    {
        if(Bus[channel].RecPatrolOk)
        {
            return ;
        }
        if(SensorAttribute[channel][addr - 1].ComFaultTime == NORMAL_STATUS)          //0xaa
        {
            SensorAttribute[channel][addr - 1].ComFaultTime = Timer.SecondCount;      //init
        }
        if( SecondOver(SensorAttribute[channel][addr - 1].ComFaultTime, System.OverSecond) > 0 ) //故障时间是否溢出
        {
            if(SensorAttribute[channel][addr - 1].bFault)          //已经报过故障，不再报
            {
                return ;
            }
            else
            {
                SensorAttribute[channel][addr - 1].bFault = 1;
                alarm.Stru.Controller = addr;
                alarm.Stru.Channel = 0;
                alarm.Stru.Address = 0;
                alarm.Stru.SonAddr = 0;
                alarm.Stru.SensorType = SensorAttribute[channel][addr - 1].SensorType;
                alarm.Stru.AlarmType = ALARM_COM_FAULT;
//					alarm.Stru.Month = 0;
//					alarm.Stru.Minute = 0;
//					alarm.Stru.Second = 0;
//					alarm.Stru.Hour = 0;
                alarm.Stru.Month = System.Time.Stru.Month;
                alarm.Stru.Minute = System.Time.Stru.Minute;
                alarm.Stru.Second = System.Time.Stru.Second;
                alarm.Stru.Hour = System.Time.Stru.Hour;
                alarm.Stru.Day = System.Time.Stru.Day;
                NeatenNetAlarmInfo(alarm);
//                    NeatenAlarmInfo(channel,addr,0,0,ALARM_COM_FAULT,SensorAttribute[channel][addr-1].SensorType,ADD);
            }
        }
    }
    else                                           //有返回，要判断是什么错误
    {
        SensorAttribute[channel][addr - 1].ComFaultTime = NORMAL_STATUS;  //0xaa
        if(SensorAttribute[channel][addr - 1].bFault )
        {
            SensorAttribute[channel][addr - 1].bFault = 0;
            alarm.Stru.Controller = addr;
            alarm.Stru.Channel = 0;
            alarm.Stru.Address = 0;
            alarm.Stru.SonAddr = 0;
            alarm.Stru.SensorType = SensorAttribute[channel][addr - 1].SensorType;
            alarm.Stru.AlarmType = ALARM_COM_FAULT | 0x80;
//			alarm.Stru.Month = 0;
//			alarm.Stru.Minute = 0;
//			alarm.Stru.Second = 0;
//			alarm.Stru.Hour = 0;
            alarm.Stru.Month = System.Time.Stru.Month;
            alarm.Stru.Minute = System.Time.Stru.Minute;
            alarm.Stru.Second = System.Time.Stru.Second;
            alarm.Stru.Hour = System.Time.Stru.Hour;
            alarm.Stru.Day = System.Time.Stru.Day;
            NeatenNetAlarmInfo(alarm);
//            NeatenAlarmInfo(channel,addr,0,0,ALARM_COM_FAULT,SensorAttribute[channel][addr-1].SensorType,REDUCE);
        }

    }
    return ;
}



void NetCheckUnProgram(uint8 addr, uint8 channel)
{
    union un_alarm_return alarm;
    if(Bus[channel].BroadcastErr == 0)          //return,
    {
        if(SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount++ >= 6) //由于未编，先用之计次数
        {
            SensorAttribute[channel][addr - 1].Sensor.Smoke.UnprogramCount = 20;
            if(SensorAttribute[channel][addr - 1].bActive == 0)
            {
                SensorAttribute[channel][addr - 1].bProgram = 0;
                SensorAttribute[channel][addr - 1].bActive = 1;
                SensorAttribute[channel][addr - 1].bFault = 1;

                alarm.Stru.Controller = addr;
                alarm.Stru.Channel = 0;
                alarm.Stru.Address = 0;
                alarm.Stru.SonAddr = 0;
                alarm.Stru.SensorType = Bus[channel].ReceiveBuff[0];//SensorAttribute[channel][addr-1].SensorType;
                alarm.Stru.AlarmType = ALARM_UNPROG;
//				alarm.Stru.Month = 0;
//				alarm.Stru.Minute = 0;
//				alarm.Stru.Second = 0;
//				alarm.Stru.Hour = 0;
                alarm.Stru.Month = System.Time.Stru.Month;
                alarm.Stru.Minute = System.Time.Stru.Minute;
                alarm.Stru.Second = System.Time.Stru.Second;
                alarm.Stru.Hour = System.Time.Stru.Hour;
                alarm.Stru.Day = System.Time.Stru.Day;
                NeatenNetAlarmInfo(alarm);
//                NeatenAlarmInfo(channel,addr,0,0,ALARM_UNPROG,Bus[channel].ReceiveBuff[0],ADD);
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

                alarm.Stru.Controller = addr;
                alarm.Stru.Channel = 0;
                alarm.Stru.Address = 0;
                alarm.Stru.SonAddr = 0;
                alarm.Stru.SensorType = Bus[channel].ReceiveBuff[0];//SensorAttribute[channel][addr-1].SensorType;
                alarm.Stru.AlarmType = ALARM_UNPROG | 0x80;
//				alarm.Stru.Month = 0;
//				alarm.Stru.Minute = 0;
//				alarm.Stru.Second = 0;
//				alarm.Stru.Hour = 0;
                alarm.Stru.Month = System.Time.Stru.Month;
                alarm.Stru.Minute = System.Time.Stru.Minute;
                alarm.Stru.Second = System.Time.Stru.Second;
                alarm.Stru.Hour = System.Time.Stru.Hour;
                alarm.Stru.Day = System.Time.Stru.Day;
                NeatenNetAlarmInfo(alarm);
//                NeatenAlarmInfo(channel,addr,0,0,ALARM_UNPROG,TYPE_NO,REDUCE);
            }
        }
    }
}

//extern void MBusCheckUnProgram(uint8 addr,uint8 channel);//20211018
uint8 NetManageCommandData(uint8 addr, uint8 channel, uint8 cmd)
{
    union un_alarm_return alarm;
    uint8 end = 0;
    uint8 i, j;
//    uint8 buff[50];
    if(channel >= LOOP_MAX)
    {
        channel = 0;
    }
    if(addr > NET_ADDR_MAX || addr == 0)
    {
        addr = 1;
    }
    if(SensorAttribute[channel][addr - 1].SensorType == TYPE_NO)
    {
        NetCheckUnProgram(addr, channel);
        return 1;
    }
    else
    {
        NetCheckComFault(addr, channel);
    }
    if(cmd != CMD_BUSM_NULL)
    {

        if(cmd == CMD_BUSM_SEND_ALARM)//20210908
        {
            Bus[channel].State = MBUS_SEND_ALARM_NET;
        }
        else if(cmd == CMD_BUSM_LINKAGE)
        {
            Bus[channel].State = MBUS_SEND_CONTROL;
        }
        else if(cmd == CMD_BUSM_CONTROL)
        {
            Bus[channel].State = MBUS_SEND_CONTROL;
        }
        else if(cmd == CMD_BUSM_RETURN_PROG)
        {
            Bus[channel].State = MBUS_RETURN_PROG;
        }

        else if(cmd == CMD_BUSM_PATROL)
        {
            Bus[channel].State = MBUS_SEND_PATROL;
        }
        else
        {
            Bus[channel].State = MBUS_SEND_PATROL;
        }
    }
    switch(Bus[channel].State)
    {
    case MBUS_SEND_TYPE_CHECK:
        if(!Bus[channel].BroadcastErr)
        {
            if(SensorAttribute[channel][addr - 1].SensorType == Bus[channel].ReceiveBuff[0])
            {
                SensorAttribute[channel][addr - 1].bSendTypeVerify = 0;
                if(SensorAttribute[channel][addr - 1].bTypeError)
                {
                    SensorAttribute[channel][addr - 1].bTypeError = 0;
                    alarm.Stru.Controller = addr;
                    alarm.Stru.Channel = 0;
                    alarm.Stru.Address = 0;
                    alarm.Stru.SonAddr = 0;
                    alarm.Stru.SensorType = SensorAttribute[channel][addr - 1].SensorType;
                    alarm.Stru.AlarmType = ALARM_TYPE_ERR | 0x80;
                    alarm.Stru.Month = System.Time.Stru.Month;
                    alarm.Stru.Minute = System.Time.Stru.Minute;
                    alarm.Stru.Second = System.Time.Stru.Second;
                    alarm.Stru.Hour = System.Time.Stru.Hour;
                    alarm.Stru.Day = System.Time.Stru.Day;
                    NeatenNetAlarmInfo(alarm);
                }
                SensorAttribute[channel][addr - 1].bSendTrait = 1;
            }
            else
            {
                if(Bus[channel].ReceiveBuff[0])
                {
                    if(!SensorAttribute[channel][addr - 1].bTypeError)
                    {
                        SensorAttribute[channel][addr - 1].bTypeError = 1;
                        alarm.Stru.Controller = addr;
                        alarm.Stru.Channel = 0;
                        alarm.Stru.Address = 0;
                        alarm.Stru.SonAddr = 0;
                        alarm.Stru.SensorType = SensorAttribute[channel][addr - 1].SensorType;
                        alarm.Stru.AlarmType = ALARM_TYPE_ERR;
//							alarm.Stru.Month = 0;
//							alarm.Stru.Minute = 0;
//							alarm.Stru.Second = 0;
//							alarm.Stru.Hour = 0;
                        alarm.Stru.Month = System.Time.Stru.Month;
                        alarm.Stru.Minute = System.Time.Stru.Minute;
                        alarm.Stru.Second = System.Time.Stru.Second;
                        alarm.Stru.Hour = System.Time.Stru.Hour;
                        alarm.Stru.Day = System.Time.Stru.Day;
                        NeatenNetAlarmInfo(alarm);
//							NeatenNetAlarmInfo(union un_alarm_return alarm)(channel,addr,0,0,ALARM_TYPE_ERR,SensorAttribute[channel][addr-1].SensorType,ADD);
                    }
                }
            }
        }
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

    case MBUS_SEND_ALARM_NET:  //20210908
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ValidBuff[0] == Bus[channel].ReceiveBuff[0])//20210908
            {
                if(++SensorAttribute[channel][addr - 1].Sensor.Controller.SendHead >= SHARE_LINK_MAX)
                {
                    SensorAttribute[channel][addr - 1].Sensor.Controller.SendHead = 0;
                }
            }
        }
        else
        {
            if(++Bus[channel].BookCnt >= 3)
            {
                for(i = 0; i < Bus[channel].BookNum; i++)  //20211201
                {
                    if(Bus[channel].BookArray[i] == (addr - 1))
                    {
                        for(j = i; j < Bus[channel].BookNum; j++) //20221130
                        {
                            Bus[channel].BookArray[j] = Bus[channel].BookArray[j + 1];
                        }
                        Bus[channel].BookArray[Bus[channel].BookNum - 1] = addr - 1;       //20211201
                        Bus[channel].BookCnt = 0;
                        break;
                    }

                }

            }
            Bus[channel].State = MBUS_SEND_PATROL;
        }
        end = 1;
        break;



    case MBUS_SEND_PATROL:   //巡检
        if(!Bus[channel].BroadcastErr)    //have return ,indicate patrol is successful
        {
            SensorAttribute[channel][addr - 1].bSendPatrol = 0;     //清巡检状态
            NetManageSensorInfo(addr, channel);
        }
        end = 1;
        break;
    case MBUS_SEND_CONTROL:
        if(!Bus[channel].BroadcastErr)
        {
            if(Bus[channel].ControlHead != Bus[channel].ControlTail)
            {
                if(Bus[channel].NumberBak >= ADDR_MAX)
                {
                    if(++Bus[channel].ControlHead >= ADDR_MAX)
                    {
                        Bus[channel].ControlHead = 0;
                    }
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
        end = 1;
        break;
    case MBUS_RETURN_PROG:
        if(!Bus[channel].BroadcastErr)
        {
            Bus[channel].State = MBUS_SEND_PATROL;
        }
        end = 1;
        break;
    default:
        end = 1;
        break;
    }
    return end;
}


uint8 NetFastFireAlarm(uint8 channel)
{
    uint8 fastFireAddr = 0;
    uint8 i, j;
    uint8 buff[10];
//    uint8 find = 0;
//    uint8 trait = 0;
//    union display_un  display;
//    union display_un_h  hDisplay;
    uint8 controller;
    if(++Bus[channel].PatrolCount >= 10)
    {
        Bus[channel].PatrolCount = 0;
        NetCommunionCommand(0, buff, CMD_BUSM_QUERY_ALARM, channel); //快速报警
        OS_Delay(2);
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

                        NetCommunionCommand(Bus[channel].NumberBak, buff, Bus[channel].FastCmd, channel);  //准备数据
                        NetManageCommandData(Bus[channel].NumberBak, channel, Bus[channel].FastCmd);      //要发送的数据是否处理完毕,
                        OS_Delay(2);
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
        else
        {
            return 0;
        }
    }
    else if(Bus[channel].PatrolCount <= 5)
    {
        if(Bus[channel].ControlTail != Bus[channel].ControlHead)
        {
            if(SensorAttribute[channel][Bus[channel].ControlBuff[Bus[channel].ControlHead] - 1].bFault)
            {
                Bus[channel].ControlBuff[Bus[channel].ControlTail] = Bus[channel].ControlBuff[Bus[channel].ControlHead];
                if(++Bus[channel].ControlHead >= NET_ADDR_MAX)
                {
                    Bus[channel].ControlHead = 0;
                }
                if(++Bus[channel].ControlTail >= NET_ADDR_MAX)
                {
                    Bus[channel].ControlTail = 0;
                }
                return 0;
            }
            OS_Delay(2);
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
                if(++Bus[channel].ControlHead >= NET_ADDR_MAX)
                {
                    Bus[channel].ControlHead = 0;
                }
                return 0;
            }
        }
        else
        {
            for(i = 0; i < Bus[channel].BookNum; i++)
            {
                if((SensorAttribute[channel][Bus[channel].BookArray[i]].SensorType == TYPE_CONTROLLER) && (SensorAttribute[channel][Bus[channel].BookArray[i]].bFault == 0))
                {
                    if(SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.SendHead != System.ShareLinkTail)
                    {
                        controller = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.SendHead].Stru.Controller;
                        if((SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.Book[0] == controller) || (SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.Book[1] == controller) || (SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.Book[2] == controller) || (SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.Book[3] == controller))
                        {
                            Bus[channel].NumberBak = Bus[channel].BookArray[i] + 1;
                            for(j = 0; j < 16; j++)
                            {
                                Bus[channel].FastBuff[j] = System.ShareLinkBuff[SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.SendHead].Array[j];//20211122
                            }
                            Bus[channel].FastCmd = CMD_BUSM_SEND_ALARM;
                            return 1;
                        }
                        else
                        {
                            if(++SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.SendHead >= SHARE_LINK_MAX)
                            {
                                SensorAttribute[channel][Bus[channel].BookArray[i]].Sensor.Controller.SendHead = 0;

                            }
                        }

                    }
                }
            }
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
// *  创建人：      黄岭
// *  函数功能：    系统巡检，处理所有控制器的功能。
// *  修改日期：    2014年11月18日
// *  输入参数：    channel  select loop
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetBusPatrol(uint8 channel)//总线巡检
{
    uint8 end, i;
    uint8 buff[20];
//	uint8 test[50];
    FeedWatchDog();
//	for(i =  0;i < 14;i++)
//	{
//		buff[i] = i;
//	}
//	OS_Delay(50);
//	NetCommunionCommand(0,buff,CMD_BUSM_SEND_ALARM,channel);     //准备数据
//	if(NetManageCommandData(0,channel,CMD_BUSM_SEND_ALARM))        //要发送的数据是否处理完毕,
//	{
//		buff[0] = 0;
//	}

////	return ;
//	OS_Delay(50);
//	buff[0] = 0;
//	NetCommunionCommand(0,buff,CMD_BUSM_RETURN_ALARM,channel);     //准备数据
//	if(!Bus[channel].BroadcastErr)
//	{
//		test[0] = Bus[channel].ReceiveBuff[0];
//		test[1] = Bus[channel].ReceiveBuff[1];
//		test[2] = Bus[channel].ReceiveBuff[2];
//		test[3] = Bus[channel].ReceiveBuff[3];
//		OS_Delay(3);
//		buff[0] = 1;
//		NetCommunionCommand(0,buff,CMD_BUSM_RETURN_ALARM,channel);
//		if(!Bus[channel].BroadcastErr)
//		{
//			test[4] = Bus[channel].ReceiveBuff[0];
//			test[5] = Bus[channel].ReceiveBuff[1];
//			test[6] = Bus[channel].ReceiveBuff[2];
//			test[7] = Bus[channel].ReceiveBuff[3];
//		}
//		else
//		{
//			test[0] = 0;
//		}
//	}
//	OS_Delay(50);
//	for(i =  0;i < 14;i++)
//	{
//		buff[i] = i;
//	}
//	NetCommunionCommand(0,buff,CMD_BUSM_LINKAGE,channel);     //准备数据
//	if(NetManageCommandData(0,channel,CMD_BUSM_LINKAGE))        //要发送的数据是否处理完毕,
//	{
//		buff[0] = 0;
//	}
////	if(NetManageCommandData(0,0,CMD_BUSM_RETURN_ALARM))        //要发送的数据是否处理完毕,
////	{
////		buff[0] = 0;
////	}
//	return ;
//
//
    if(0 == Bus[channel].NumberMain)
    {
        Bus[channel].NumberMain = 1;                         //防止出错
    }
    if(0 == NetFastFireAlarm(channel))       //是否有要快速报警的部件，如果有，放在Bus[channel].NumberBak中
    {
        Bus[channel].NumberBak = Bus[channel].NumberMain;
        while(1)
        {
//			if(Bus[channel].Null)
//			{
//				MBusOutEnable(ON,channel);
//				MBusOutput(MBUS_LOW,channel);
//				OS_Delay(2);
//                return; //20230715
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
                if(Bus[channel].NumberMain > MAX_BUS_REC)
                {
                    Bus[channel].NumberMain = 1;
//					Bus[channel].LoopCount++;
//					if(Bus[channel].LoopCount++ > 10)    //used for acitve check
//					{
//						 Bus[channel].LoopCount = 3;
//					}
                }
                if(Bus[channel].Null)
                {
                    MBusOutEnable(ON, channel, System.bNetMode);
                    MBusOutput(MBUS_LOW, channel, System.bNetMode);
                    OS_Delay(2);
                }
                continue; //20220720
            }
        }
        NetCommunionCommand(Bus[channel].NumberBak, buff, CMD_BUSM_NULL, channel);  //准备数据
        if(NetManageCommandData(Bus[channel].NumberBak, channel, CMD_BUSM_NULL))      //要发送的数据是否处理完毕,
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
        for(i = 0; i < 16; i++)
        {
            buff[i] = Bus[channel].FastBuff[i];
        }
//		buff[0] = Bus[channel].FastBuff[0];
//		buff[1] = Bus[channel].FastBuff[1];
//		buff[2] = Bus[channel].FastBuff[2];
//		buff[3] = Bus[channel].FastBuff[3];
        NetCommunionCommand(Bus[channel].NumberBak, buff, Bus[channel].FastCmd, channel);  //准备数据
        if(NetManageCommandData(Bus[channel].NumberBak, channel, Bus[channel].FastCmd))      //要发送的数据是否处理完毕,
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
        if(Bus[channel].NumberMain > NET_ADDR_MAX)
        {
            Bus[channel].NumberMain = 1;
        }
        Bus[channel].NumberBak = 0;
    }
    return;
}

//uint8 NetSetSensorProg(uint8 addr ,uint8 sta[],uint8 channel)//20201031
//{
//    uint8 buff[20];
//    uint8 i;
//	if(sta[0] > 32)
//    {
//        return 2;   //超限
//    }
//    OS_Delay(10);
//    buff[0] = (channel << 5) + sta[0];  //biaoqian
//    for(i = 1;i <= 8;i++)
//    {
//        buff[i] = sta[i];//Bus[channel].ProgData[sta[0] * 8 + i].Stru.Device.Module.DeviceType;
//    }
//    NetCommunionCommand(addr,buff,CMD_BUSM_SET_PROG,channel);
//    if(!Bus[channel].BroadcastErr)
//    {
//       return  1;
//    }
//    else
//    {
//       return 0;
//    }
//}

//uint8 MBusQuerySensorHistory(uint8 channel,uint8 addr,uint8 sta[])//20201031
//{
////	uint16 dat;
//    uint8 buff[20];
////    uint8 i;
//    OS_Delay(10);
//    buff[0] = sta[0];  //
//	buff[1] = sta[1];
//    MBusCommunionCommand(addr,buff,CMD_BUSM_QUERY_HISTORY,channel);
//    if(!Bus[channel].BroadcastErr)
//    {
//       return  1;
//    }
//    else
//    {
//       return 0;
//    }
//}









// ********************************************************************
// *  函数名：      LearnSelf
// *  创建日期：    2021年04月03日
// *  创建人：      黄岭
// *  函数功能：    在8的倍数整点时，命令控制器计算平均值 ，8小时一次
// *  修改日期：    2021年04月03日
// *  输入参数：    无
// *  输出参数：    无
// *  返回信息：    无
// ********************************************************************
void NetInterval(uint8 channel, uint8 onOff)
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
        NetCommunionCommand(0, buff, CMD_BUSM_INTERVAL, channel);   //clear alarm broadcast command
        buff[0] = 3;
    }
    for(i = 0; i < 3; i++)
    {
        OS_Delay(8);
        NetCommunionCommand(0, buff, CMD_BUSM_INTERVAL, channel);   //clear alarm broadcast command
    }
}




// ********************************************************************
// *  函数名：      QueryIdOne
// *  创建日期：    2017年08月28日
// *  创建人：      黄岭
// *  函数功能：    查询前三个字节的ID
// *  修改日期：    2017年08月28日
// *  输入参数：    unit8,uint8
// *  输出参数：    无
// *  返回信息：    uint8
// ********************************************************************
uint8 NetQueryIdOne(uint8 channel)
{
    uint16 i;
    uint8 buff[10];
    NetCommunionCommand(0, buff, CMD_BUSM_QUERY_ID1, channel);   //登录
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
uint8 NetSetSensorAddress(uint8 addr, uint8 channel)
{
    OS_Delay(8);
    Bus[channel].ValidVerify = 1;
    Bus[channel].ValidBuff[0] = addr;
    NetCommunionCommand(addr, Bus[channel].SensorID, CMD_BUSM_SET_ADDRESS, channel);
    if(!Bus[channel].BroadcastErr)                       //如果成功
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}


uint8 NetSetSensorLed(uint8 addr, uint8 sta, uint8 channel)
{
    uint8 buff[2];
    if(sta)
    {
        OS_Delay(10);
        buff[0] = 0x01;
        NetCommunionCommand(addr, buff, CMD_BUSM_SET_LED, channel);
    }
    else
    {
        OS_Delay(10);
        buff[0] = 0x00;
        NetCommunionCommand(addr, buff, CMD_BUSM_SET_LED, channel);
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

void NetMuteAllSensor(uint8 channel)
{
    uint8 i;
    uint8 buff[8];
    if(channel >=LOOP_MAX)
    {
        channel = 1;
    }
    for(i = 0; i < 3; i++)
    {
        NetCommunionCommand(0, buff, CMD_BUSM_MUTE, channel);
        OS_Delay(6);
    }
}

uint8 NetSetOneAddress(uint8 channel, uint8 addr)
{
    if(addr > NET_ADDR_MAX || addr == 0)
    {
        return NOK;
    }
    if(NetSetSensorAddress(addr, channel))
    {
        return OK;
    }
    else
    {
        return NOK;
    }
}

void NetClearSensorAlarm(uint8 channel)
{
    uint16 i;
    uint8 buff[8];
    for(i = 0; i < 3; i++)
    {
        NetCommunionCommand(0, buff, CMD_BUSM_CLEAR_ALARM, channel);   //clear alarm broadcast command
        OS_Delay(10);
    }
}

void NetResetAllSensor(uint8 channel)
{
    uint8 i;
    uint8 buff[8];
    if(channel >=LOOP_MAX)
    {
        channel = 1;
    }
    for(i = 0; i < 3; i++)
    {
        NetCommunionCommand(0, buff, CMD_BUSM_RESET, channel);   //clear alarm broadcast command
        OS_Delay(3);
    }
    Bus[channel].Cmd = CMD_BUS_PATROL;
}
void NetLearnSelf(uint8 channel, uint8 addr)
{
    uint8 buff[10];
    buff[0] = 0xff;
    OS_Delay(3);
    NetCommunionCommand(addr, buff, CMD_BUSM_LEARN, channel);   //clear alarm broadcast command

}
uint8 NetAddSensorRecord(uint16 count, uint8 channel)
{
    uint16 j;
    for(j = 0; j < count; j++)
    {
        if( SensorRecord[j].IdArray[0] == Bus[channel].SensorID[0]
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
    return 1;

}

uint8 NetQueryIdTwo(uint8 channel)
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
        OS_Delay(3);
        NetCommunionCommand(0, Bus[channel].SensorFrontID, CMD_BUSM_QUERY_ID2, channel);   //登录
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

            if(Bus[channel].RecordCount < NET_ADDR_MAX)
            {
                if(NetAddSensorRecord(Bus[channel].RecordCount, channel))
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

void NetRecordBusDevice(uint8 channel)
{
    uint16 cnt;
    uint8 buff[8];
    if(channel >=LOOP_MAX)
    {
        return;
    }
    Bus[channel].RecordCount = 0;
    for( cnt = 0; cnt < 8; cnt++ )
    {
        OS_Delay(3);
        NetCommunionCommand(0, buff, CMD_BUSM_INFORM_LOGIN, channel);

    }
    cnt = 0;
    while( cnt < 40 )
    {
        if(0 == Bus[channel].Login)
        {
            break;
        }
        OS_Delay( 3 );
        if( NetQueryIdOne(channel))
        {
            cnt = 0;
            NetQueryIdTwo(channel);
        }
        else
        {
            cnt++;
        }
    }
    OS_Delay(5);
}
uint8 NetReturnSensorProg(uint8 channel, uint8 addr, uint8 sta[]) //20201031
{
//	uint16 dat;
    uint8 buff[20];
//    uint8 i;
    OS_Delay(10);
    buff[0] = sta[0];  //
    buff[1] = sta[1];
    NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_PROG, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        return 0;
    }
}


uint8 NetSetSensorProg(uint8 addr, uint8 sta[], uint8 channel) //20201031
{
    uint8 buff[20];
    uint8 i;
//	if(sta[0] > 128)   //20211220 32 change to 128
//    {
//        return 2;   //超限
//    }
    OS_Delay(3);
    buff[0] = /*(channel << 5) + */sta[0];  //biaoqian
    for(i = 0; i < 10; i++)
    {
        buff[i] = sta[i];//Bus[channel].ProgData[sta[0] * 8 + i].Stru.Device.Module.DeviceType;
    }
    NetCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        OS_Delay(3);
        NetCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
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






uint8 NetAutoRegister(uint8 addr, uint8 sta[], uint8 channel) //20201031
{
    uint8 buff[20];
    uint8 i;
//	if(sta[0] > 128)   //20211220 32 change to 128
//    {
//        return 2;   //超限
//    }
    OS_Delay(3);
//    buff[0] = /*(channel << 5) + */sta[0];  //biaoqian
    for(i = 0; i < 10; i++) //20220518 9->10
    {
        buff[i] = sta[i];//Bus[channel].ProgData[sta[0] * 8 + i].Stru.Device.Module.DeviceType;
    }
    NetCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
    if(!Bus[channel].BroadcastErr)
    {
        return  1;
    }
    else
    {
        OS_Delay(3);
        NetCommunionCommand(addr, buff, CMD_BUSM_SET_PROG, channel);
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

uint8 NetQueryValue(uint8 channel, uint8 addr)
{
    uint8 buff[2];
    if(SensorAttribute[channel][addr - 1].SensorType == TYPE_EPS)
    {
        buff[0] = RET_POWER_BATTERY1 + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[0] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(5);
        buff[0] = RET_POWER_BATTERY2 + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[1] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
        OS_Delay(5);
        buff[0] = RET_POWER_DISCHARGE_CURRENT + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[2] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(5);
        buff[0] = RET_POWER_DISCHARGE_VOLT + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[3] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(5);
        buff[0] = RET_POWER_CHARGE_VOLT + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[4] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }

        OS_Delay(5);
        buff[0] = RET_VALUE_2C + 0x80;   //返回二个字节
        NetCommunionCommand(addr, buff, CMD_BUSM_RETURN_MEMORY, channel);
        if(Bus[channel].BroadcastErr == 0)
        {
            SensorAttribute[channel][addr - 1].Sensor.Power.Value[5] = Bus[channel].ReceiveBuff[0] * 256 + Bus[channel].ReceiveBuff[1];
        }
        else
        {
            return NOK;
        }
    }
    return OK;

}
extern void SendBusCmd(uint8 cmd, uint8 dat[], uint8 len);
void NetTask(uint8 channel)
{
    uint16 i;
    uint8 buff[50];
//	union un_alarm_return alarm;
    switch(Bus[channel].Cmd)
    {
    case CMD_BUS_PATROL:
        NetBusPatrol(channel);   //总线巡检
        break;
    case CMD_BUS_SET_LED:
        if(NetSetSensorLed(Bus[channel].LedAddr, Bus[channel].LedData, channel))
        {
            SendAnswer(1, CMD_BUS_SET_LED);
        }
        else
        {
            SendAnswer(0, CMD_BUS_SET_LED);
        }
        Bus[channel].Cmd = CMD_BUS_PATROL;
        break;
    case CMD_BUS_ASK_VALUE:
        NetQueryValue(channel, Bus[channel].SpyAddr);
        Bus[channel].Cmd = CMD_BUS_PATROL;
        break;
    case CMD_BUS_LOGIN:
        Bus[channel].Login = 1;
        NetRecordBusDevice(channel);
        Bus[channel].Login = 0;
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
    case CMD_BUS_SET_ADDR:
        if(NetSetOneAddress(channel, Bus[channel].SpyAddr) == OK)
        {
            SendAnswer(1, CMD_BUS_SET_ADDR);
        }
        else
        {
            SendAnswer(0, CMD_BUS_SET_ADDR);
        }
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
    case CMD_BUS_ACT_ADDR:

        if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].Isolate == TRAIT_ISOLATE)
        {
            SendAnswer(RESULT_ISOLATE, CMD_BUS_ACT_ADDR);
        }
        else if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].bFault)
        {
            SendAnswer(0, CMD_BUS_ACT_ADDR);
        }
        else
        {
            if((SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OUTPUT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INOUTPUT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SOUND_LIGHT)
//                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_OPEN)
//                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_BI_OPEN)
//                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_DIRECT_MODULE)
//                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_SHUT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_LIGHT_D)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_FLOODLIGHT)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_INDICATOR_FLOOR_D)
                    || (SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_EPS))
            {
                if(NetControlModuleByAddress(channel, Bus[channel].ActAddr, Bus[channel].ActData) == OK)
                {
                    SendAnswer(1, CMD_BUS_ACT_ADDR);
//                            if(Bus[channel].ActData)
//                            {
//                                if((SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType <= TYPE_INDICATOR_FLOOR_D))
//                                {
//
//									alarm.Stru.SensorType = SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType;
//									alarm.Stru.AlarmType = ALARM_EMERGENCY;
//									alarm.Stru.Address = 0;
//									alarm.Stru.Channel = 0;
//									alarm.Stru.Controller = Bus[channel].ActAddr;
//									alarm.Stru.Status = 0;
//									if(SensorAttribute[channel][Bus[channel].ActAddr - 1 ].SensorType == TYPE_EPS)
//									{
//										alarm.Stru.Month = System.Time.Stru.Month;
//										alarm.Stru.Minute = System.Time.Stru.Minute;
//										alarm.Stru.Second = System.Time.Stru.Second;
//										alarm.Stru.Hour = System.Time.Stru.Hour;
//										alarm.Stru.Day = System.Time.Stru.Day;
//									}
//									NeatenNetAlarmInfo(alarm);
////                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,0,ALARM_EMERGENCY,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
//                                }
//                                else
//                                {
//                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,1);
//                                }
//                            }
//                            else
//                            {
//                                if((SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType >= TYPE_INDICATOR_LIGHT) && (SensorAttribute[channel][Bus[channel].ActAddr -1].SensorType <= TYPE_INDICATOR_FLOOR_D))
//                                {
//                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,0,ALARM_EMERGENCY,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0);
//                                }
//                                else
//                                {
//									NeatenNetAlarmInfo(alarm);
//                                    NeatenAlarmInfo(channel,Bus[channel].ActAddr,0,0,ALARM_ACT,SensorAttribute[channel][Bus[channel].ActAddr - 1].SensorType,0);
//                                }
//
//
//                            }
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
        else if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].bFault)
        {
            SendAnswer(0, CMD_BUS_ACT_ADDR);
        }
        else
        {
            if((SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_PRESS_GATEWAY)
                    || (SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_EPS))
            {
                if(NetControlUnit(channel, Bus[channel].SpyAddr, Bus[channel].SpyBuff) == OK)
                {
                    SendAnswer(1, CMD_BUS_ACT_ADDR);
                }
                else
                {
                    SendAnswer(0, CMD_BUS_ACT_ADDR);
                }
            }
            else if(SensorAttribute[channel][Bus[channel].SpyAddr - 1 ].SensorType == TYPE_CONTROLLER)
            {
                if(NetControlUnit(channel, Bus[channel].SpyAddr, Bus[channel].SpyBuff) == OK)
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
        NetResetAllSensor(channel);
        memset(&Bus[channel], 0, sizeof(struct BusStr) - 1000); //20220630
        MBusOutput(MBUS_HIGH, channel, System.bNetMode); //20200117
        while(0 == System.bConfigOk)
        {
            OS_Delay(2);
            NetCommunionCommand(0, buff, CMD_BUSM_PATROL, channel);  //准备数据
        }
        MBusInit(channel);
        Bus[channel].LoopErrCnt = 0;
        Bus[channel].OverLoadCnt = 0;
        Bus[channel].InitOver = 0x55;//20201224
        OS_Delay(100);
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
    case CMD_BUS_MUTE:
        NetMuteAllSensor(channel);
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
    case CMD_BUS_INTERVAL:
        NetInterval(channel, Bus[channel].SoundOn);
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
    case CMD_BUS_LEARN:
        NetLearnSelf(channel, Bus[channel].SpyBuff[0]);         //判断是否计算平均值
        Bus[channel].Cmd = CMD_BUS_PATROL ;
        break;
//			case CMD_BUS_AUTO_REG:
//				if(NetAutoRegister(Bus[channel].SpyAddr,Bus[channel].SpyBuff,channel))
//				{
//                    SendAnswer(1,CMD_BUS_SET_PROG);
//				}
//				else
//				{
//                    SendAnswer(0,CMD_BUS_SET_PROG);
//				}
//				Bus[channel].Cmd = CMD_BUS_PATROL;
//				break;
//
    case CMD_BUS_SET_PROG:  //20201031
        if(NetSetSensorProg(Bus[channel].SpyAddr, Bus[channel].SpyBuff, channel))
        {
            SendAnswer(1, CMD_BUS_SET_PROG);
        }
        else
        {
            SendAnswer(0, CMD_BUS_SET_PROG);
        }
        Bus[channel].Cmd = CMD_BUS_PATROL;
        break;
    case CMD_BUS_RETURN_PROG:  //20220330
        if(NetReturnSensorProg(channel, Bus[channel].SpyAddr, Bus[channel].SpyBuff))
        {
            for(i = 0; i < 4; i++)
            {
                buff[i] = Bus[channel].ReceiveBuff[i];
            }
            SendBusCmd(CMD_BUS_RETURN_PROG, buff, 4);
        }
        else
        {
            SendAnswer(0, CMD_BUS_RETURN_PROG);
        }
        Bus[channel].Cmd = CMD_BUS_PATROL;
        break;
    default:
        NetBusPatrol(channel);   //总线巡检
        Bus[channel].Cmd = CMD_BUS_PATROL;
        break;
    }
}




