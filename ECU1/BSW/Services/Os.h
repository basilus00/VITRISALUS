#ifndef OS_H
#define OS_H

#include "Std_Types.h"
#include <stdint.h>  
#include "Rte_RainWiperControl.h"
// #include "osek.h"

/* Task ID definitions */
#define TASK_ReadRainSensor     0
#define TASK_ReadUserInput      1
#define TASK_WiperControl       2
#define TASK_SendWiperData      3
#define TASK_COUNT              4

/* Event ID definitions */
#define EVT_ReadRainDensity       (1 << 0)
#define EVT_ReadUserInput         (1 << 1)
#define EVT_ProcessWiper          (1 << 2)
#define EVT_DataReady             (1 << 3)

enum OsCfg_TaskIDs
{
	ReadRainSensor_Task,
    ReadUserInput_Task,
	WiperControl_Task,
	SendWiperData_Task
};
/* Define EventMaskType if not already defined */
typedef uint32 EventMaskType; 

#endif /* OS_H */