#ifndef RTE_RAIN_SENSOR_H
#define RTE_RAIN_SENSOR_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"
#include "IoHwAb_RainSensor.h"


extern uint8 RainDensity;
/*----------------------------------------------------------------------------*/
/* APIs for Application to call down into BSW                                 */
/*----------------------------------------------------------------------------*/

/* API to read rain density */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Call_RP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity);

/* API to write rain density data to other SWCs */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity);

/*----------------------------------------------------------------------------*/
/* APIs for OS (BSW) to call up into Application (Runnable)                  */
/*----------------------------------------------------------------------------*/

/* Runnable to acquire rain density data */
FUNC(void, RTE_CODE) Rte_Call_PP_GetRainDensity(void);


#endif