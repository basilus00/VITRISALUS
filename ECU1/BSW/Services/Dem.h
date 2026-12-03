#ifndef DEM_H
#define DEM_H

#include "Compiler.h"    
#include "Std_Types.h"   

/* Fault codes (EventId) */
#define EVENT_01 1  // Rain Sensor Circuit Malfunction
#define EVENT_02 2  // Unstable Rain Sensor Signal
#define EVENT_03 3  // No Rain Sensor Signal
#define EVENT_04 4  // Wiper Motor Control Malfunction
#define EVENT_05 5  // Washer Pump Control Malfunction
#define EVENT_06 6  // Lost Communication with Rain Sensor via CAN
#define EVENT_07 7  // Wiper System ECU Memory Failure

/* Event status (EventStatus) */
#define DEM_EVENT_STATUS_PASSED 0x00  // Event passed
#define DEM_EVENT_STATUS_FAILED 0x01  // Event failed

typedef uint16 Dem_EventIdType;
typedef uint8 Dem_EventStatusType;

/* Structure storing fault information */
typedef struct {
    Dem_EventIdType EventId;
    Dem_EventStatusType EventStatus;
} Dem_ErrorEventType;

/* Size of fault array */
#define MAX_EVENTS 7

/* Event array; all events default to EventStatus DEM_EVENT_STATUS_PASSED */
extern Dem_ErrorEventType eventArray[MAX_EVENTS];

FUNC(Std_ReturnType, DEM_CODE) Dem_SetEventStatus(
    Dem_EventIdType EventId,
    Dem_EventStatusType EventStatus
);
#endif /* DEM_H */