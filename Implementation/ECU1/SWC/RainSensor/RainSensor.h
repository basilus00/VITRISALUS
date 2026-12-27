#ifndef RAIN_SENSOR_H
#define RAIN_SENSOR_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

/*----------------------------------------------------------------------------*/
/* API Declarations (Functions called by Scheduler or other SWCs)             */
/*----------------------------------------------------------------------------*/

/* Initialize rain sensor */
FUNC(void, AUTOMATIC) RainSensor_Init(void);

/* Runnable API - Read rain density */
FUNC(void, AUTOMATIC) GetRainDensity(void);


#endif