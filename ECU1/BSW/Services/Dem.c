#include "Dem.h"

/* Initialize fault array with default PASSED status */
Dem_ErrorEventType eventArray[] = {
    {EVENT_01, DEM_EVENT_STATUS_PASSED},
    {EVENT_02, DEM_EVENT_STATUS_PASSED},
    {EVENT_03, DEM_EVENT_STATUS_PASSED},
    {EVENT_04, DEM_EVENT_STATUS_PASSED},
    {EVENT_05, DEM_EVENT_STATUS_PASSED},
    {EVENT_06, DEM_EVENT_STATUS_PASSED},
    {EVENT_07, DEM_EVENT_STATUS_PASSED}
};

/* Update event status in the DEM system */
FUNC(Std_ReturnType, DEM_CODE) Dem_SetEventStatus(
    Dem_EventIdType EventId,
    Dem_EventStatusType EventStatus
) {
	uint8 i;
    for (i = 0; i < MAX_EVENTS; i++) {
        if (eventArray[i].EventId == EventId) {
            eventArray[i].EventStatus = EventStatus;
            return E_OK;
        }
    }
    return E_NOT_OK;
}