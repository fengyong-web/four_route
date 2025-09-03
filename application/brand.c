#include "bus.h"
#include "brand.h"
#include "system.h"

extern void MBusCommunionCommand(uint8 addr, uint8 buff[], uint8 cmd, uint8 channel);

//允许巡检或启动等，归一化
uint8 CanWork(uint8 channel,uint8 address)
{
	//没有隔离，并且品牌错误没有
 if(	((TRAIT_ACTIVE == SensorAttribute[channel][address - 1].Isolate)|| (TRAIT_BAK == SensorAttribute[channel][address - 1].Isolate))
              &&(0 == SensorAttribute[channel][address - 1].bBrandError))
      return 1;
 else return 0;
	
}


//注意，调用的时候，地址已经减去1
uint8 IsFaultModule(uint8 channel,uint8 addr)
{
        if(SensorAttribute[channel][addr ].ComFaultTime == NORMAL_STATUS)          //0xaa
        {
            return 0;
        }
				//当故障时间达到设定时间一半时，就是潜在故障的设备
        if( SecondOver(SensorAttribute[channel][addr].ComFaultTime, System.OverSecond/2) > 0 ) //故障时间是否溢出
        {

					  return 1;
				}
				return 0;
}

int test_fault_check[2]={0};
int test_normal_fault_check[2]={0};
//int test_normal_check[2]={0};
//处理即将报故障以及报故障的设备，增加巡检时间，每次处理当前回路的一个设备
//返回，如果进行了巡检，那么就返回1，如果没有找到符合条件的，返回0，调用程序可能会巡检空地址
uint8  CheckFaultModule(uint8 channel)
{
	int i;
	uint8 address;
  uint8 buff[20];
	if(channel ==0)
		   address=9;
	for(i=0;i<ADDR_MAX;i++)
	{
		address=(i+Bus[channel].FaultAddrFast)%(ADDR_MAX);
		if(!IsFaultModule(channel,address))
			  continue;
		//间隔不能小于1秒，防止频繁巡检；
		if(SensorAttribute[channel][address].ComFaultTimeFast == Timer.SecondCount)     
			  continue;
		SensorAttribute[channel][address].ComFaultTimeFast = Timer.SecondCount;
		Bus[channel].FaultAddrFast=address+1;
		if(channel ==0 && Bus[channel].FaultAddrFast ==52)
			  test_fault_check[channel]++;
//		test_normal_check[channel]=2;
		
    MBusCommunionCommand(Bus[channel].FaultAddrFast, buff, CMD_BUSM_NULL, channel);  //准备数据
    MBusManageCommandData(Bus[channel].FaultAddrFast, channel, CMD_BUSM_NULL);      //处理当前的故障信息
		Bus[channel].FaultAddrFast++;
		
		
		
    if(Bus[channel].FaultAddrFast > ADDR_MAX)
    {
       Bus[channel].FaultAddrFast = 1;
    }
		return 1;
	}
  	
	return 0;
	
}




uint8 MBusQueryIdTwoBrand(uint8 channel)
{
    uint8  ok = 0;
    uint8 i;

//    uint8 buff[8];

        if(!Bus[channel].NeedCheckBrand)
        {
            return ok;
        }
        MBusCommunionCommand(0, Bus[channel].SensorFrontID, CMD_BUSM_QUERY_ID2, channel);   //登录
        if(!Bus[channel].BroadcastErr)                       //如果成功
        {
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
    return ok;
}

//清除总线部件登录状态
//开机运行一次
void ClearLoginStatus(uint8 channel)
{
    uint16 cnt;
    uint8 buff[8];
    if(channel > 1)
    {
        return;
    }
    Bus[channel].RecordCount = 0;
    for( cnt = 0; cnt < 8; cnt++ )
    {
        OS_Delay(10);
        MBusCommunionCommand(0, buff, CMD_BUSM_INFORM_LOGIN, channel);

    }
    Bus[channel].NoAnswerCount = 0;
}

//
void  BrandCheckDisable(uint8  channel)
{
   Bus[channel].NeedCheckBrand =0;	
	
}




//处理品牌识别
void ProcessLoginModule(uint8 channel)
{


    if(++Bus[channel].LoginCount <= 37)
    {
        return;
    }

    Bus[channel].LoginCount = 0;

//下面这一行要去掉，测试用
//    Bus[channel].NeedCheckBrand = 1;
    //等待CPU板发来的品牌信息，如果没有，不进行此项操作，可以兼容旧的主板软件
    if(!Bus[channel].NeedCheckBrand)
        return;
//		System.Id[0]=1<<3;
//如果有火警，防止出现电压不够，就不再检查品牌
    if(System.bFire)
        return;
    if(!Bus[channel].HaveReset)
    {
        ClearLoginStatus(channel);
        Bus[channel].HaveReset = 1;

        return;
    }
    if(Bus[channel].NoAnswerCount < NO_ANSWER_TIMES)
    {

        RecordOneModule(channel);
    }
    else
    {
			//隔几分钟再登录
        if(Bus[channel].LoginCount2++ > 50)
        {
						RecordOneModule(channel);
            Bus[channel].LoginCount2 = 0;

        }
    }

}


//每次登录一个地址
//
uint8 RecordOneModule(uint8 channel)
{

    if(Bus[channel].Login)//如果通过主板发来的命令在登录，那就不进行品牌检查了
    {
        return 0;
    }
    OS_Delay( 10 );
    if( MBusQueryIdOne(channel) )
    {
        Bus[channel].NoAnswerCount = 0;
        MBusQueryIdTwoBrand(channel);
        return 1;   //登录成功
    }
    else
    {
        Bus[channel].NoAnswerCount++;
			  if(Bus[channel].NoAnswerCount>NO_ANSWER_TIMES)
					   Bus[channel].NoAnswerCount=NO_ANSWER_TIMES+1;
        return 0;  //没有返回
    }


}


void CheckBrand(uint8  channel, uint8 count)
{
    uint8  address;
	  address = SensorRecord[count].Address;
    if((SensorRecord[count].IdArray[0] & 0xf8)  != (System.Id[0] & 0xf8))
    {
        //类型不匹配，报品牌错误
        if(SensorAttribute[channel][address - 1].bBrandError == 0)
        {   
            NeatenAlarmInfo(channel, address, 0, 0, ALARM_BRAND, SensorAttribute[channel][address - 1].SensorType, ADD);
            SensorAttribute[channel][address - 1].bBrandError = 1;
        }
    }
		else 
		{   //减少
        if(SensorAttribute[channel][address - 1].bBrandError == 1)
        {
            NeatenAlarmInfo(channel, address, 0, 0, ALARM_BRAND, SensorAttribute[channel][address - 1].SensorType, REDUCE);
            SensorAttribute[channel][address - 1].bBrandError = 0;
        }
		}
}
