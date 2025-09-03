#include "bus.h"
extern struct BusStr   Bus[LOOP_MAX];
void ProcessLoginModule(uint8 channel);
extern struct data_stru SensorAttribute[LOOP_MAX][ADDR_MAX];// __attribute__ ((section ("RW_IRAM2"), zero_init));
extern struct TimeStr Timer;
extern uint8 MBusManageCommandData(uint8 addr, uint8 channel, uint8 cmd);
uint8 MBusAddSensorRecord(uint16 count, uint8 channel);
 uint8  CheckFaultModule(uint8 channel);
 uint8 RecordOneModule(uint8 channel);
 uint8 MBusQueryIdOne(uint8 channel);
 void  BrandCheckDisable(uint8  channel);
void CheckBrand(uint8  channel, uint8 count);

