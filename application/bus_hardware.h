#ifdef  BUS_HARDWARE_H

#else 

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



void MBusMatchEnable(uint8 status, uint8 channel);
void MBusSetMatchValue(uint32 value, uint8 channel);
uint32 MBusReadTcValue(uint8 channel);
void OpenTimer(uint8 channel);
void CloseTimer(uint8 channel);
extern void MBusOutput(uint8 cmd, uint8 channel, uint8 mode);
void SetSampleMode(uint8 mode);
#endif
