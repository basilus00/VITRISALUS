#ifndef OS_H
#define OS_H

#include "Std_Types.h"  // AUTOSAR standard data types
#include <stdint.h>     // uint32 for EventMaskType
#include "Rte_RainWiperActuator.h"  // RTE interface

/* Task ID definitions */
#define TASK_ACTUATOR         0  // Actuator handling task (wiper motor, warning light)
#define TASK_READ_CONTROL     1  // Control signal read task
#define TASK_COUNT            2  // Total number of tasks

/* Event ID definitions */
#define EVT_CONTROL_SIGNAL_READ         (1 << 0)  // Control signal read event
#define EVT_CONTROL_SIGNAL_UPDATE      (1 << 1)  // Control signal update event

enum OsCfg_TaskIDs
{
	Actuator_Task,
    ReadControlSignal_Task,
};

/* Event mask type definition */
typedef uint32 EventMaskType; 

#endif /* OS_H */