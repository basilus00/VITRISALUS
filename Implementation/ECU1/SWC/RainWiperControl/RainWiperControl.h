#ifndef RAIN_WIPER_CONTROL_H
#define RAIN_WIPER_CONTROL_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"
#include "Com.h"  // Communication with ECU 2
#include "Nvm.h"
#include "Rte_RainWiperControl.h"

/*----------------------------------------------------------------------------*/
/* Constants used in CalcWiperSpeed                                           */
/*----------------------------------------------------------------------------*/
#define RAIN_SENSOR_THRESHOLD 20U     /* Rain threshold to activate wipers */
#define WIPER_SPEED_MAX       100U    /* Maximum wiper speed (%) */
#define WIPER_SPEED_MIN       0U      /* Minimum wiper speed (%) */
#define WIPER_SPEED_STEP      20U     /* Speed increment per step */

/*----------------------------------------------------------------------------*/
/* API Declarations (Functions called by Scheduler or other SWCs)             */
/*----------------------------------------------------------------------------*/

/* Initialize wiper control component */
FUNC(void, AUTOMATIC) RainWiperControl_Init(void);

/* Calculate wiper speed based on rain density and selected user mode */
FUNC(Std_ReturnType, AUTOMATIC) CalcWiperSpeed(P2VAR(WiperControlData, AUTOMATIC, RTE_APPL_DATA) data);

/* Runnable API - Send control signal via Com */
FUNC(Std_ReturnType, AUTOMATIC) SendControlSignal(void);

#endif