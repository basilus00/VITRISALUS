#ifndef RTE_ENGINETEMPERATURECONTROL_H
#define RTE_ENGINETEMPERATURECONTROL_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"
#include "Com.h"
#include "Dem.h"
#include "Rte_HumanInput.h"
#include "Rte_RainSensor.h"

/*----------------------------------------------------------------------------*/
/* APIs for Application to call down into BSW or other SWCs                   */
/*----------------------------------------------------------------------------*/

/* API to read rain density */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_RP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity);

/* API to write wiper control signal */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_RainWiperControl_WiperSpeed(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) wiperSpeed);

/* API to write warning signal when heavy rain occurs with wipers off */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_RainWiperControl_WarningLight(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) WarningLight);

/* API to write error data to RTE */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_NVBlock_StoreErrorToRTE(VAR(uint16, AUTOMATIC) errorData);

/* API to read user input signal from RTE */
FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_RP_HumanInput_GetWiperMode(P2VAR(WiperModeType, AUTOMATIC, RTE_APPL_DATA) userMode);

FUNC(Std_ReturnType, RTE_CODE)
Rte_Call_RainWiperControl_ReportToDem(VAR(uint16, AUTOMATIC) EventId,
                                         VAR(uint8, AUTOMATIC) EventStatus);

FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_PP_RainWiperControl_WiperSpeed(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) wiperSpeed);

FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_RP_RainWiperControl_WarningLight(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) warningLight);

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_PP_SignalSpeed(void);

/*----------------------------------------------------------------------------*/
/* APIs for OS (BSW) to call up into Application (Runnable)                   */
/*----------------------------------------------------------------------------*/

// Runnable to calculate wiper speed
FUNC(void, RTE_CODE) Rte_Call_PP_CalcWiperSpeed(WiperControlData* data);

// Runnable to send control signal
FUNC(void, RTE_CODE) Rte_Call_PP_SendControlSignal(void);

#endif /* RTE_ENGINETEMPERATURECONTROL_H */