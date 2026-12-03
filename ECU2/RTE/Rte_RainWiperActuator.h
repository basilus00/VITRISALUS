#ifndef RTE_RAINWIPERACTUATOR_H
#define RTE_RAINWIPERACTUATOR_H

#include "Compiler.h"
#include "Std_Types.h"
#include "Det.h"
#include "Dem.h"
#include "D:\FPT AUTOSAR\AUTOSAR\Mock_Project_Long\ECU2\BSW\Services\Com.h"
#include "IoHwAb_RainWiperActuator.h"
#include "RainWiperActuator.h"

#define RTE_OK       E_OK
#define RTE_NOT_OK   E_NOT_OK

#define RTE_E_PARAM_POINTER    0x01U
#define RTE_E_PARAM_CONFIG     0x02U
#define RTE_E_NOT_INITIALIZED  0x03U
#define RTE_E_PARAM_DUTYCYCLE  0x04U
#define RTE_E_PARAM_LEVEL      0x05U
#define RTE_E_PARAM_CHANNEL    0x06U

typedef struct {
    VAR(boolean, RTE_VAR) isEnabled;
} Rte_RainWiperActuatorConfigType;


typedef RainWiper_ControlDataType Rte_ControlDataType;

FUNC(void, RTE_CODE) Rte_InitRainWiperActuator(
    P2CONST(Rte_RainWiperActuatorConfigType, RTE_CONST, AUTOMATIC) config
);

FUNC(Std_ReturnType, RTE_CODE) Rte_ChangeSpeedWiper(
    VAR(Pwm_ChannelType, RTE_APPL_DATA) channelId,
    VAR(uint8, RTE_APPL_DATA) dutyCycle
);

FUNC(Std_ReturnType, RTE_CODE) Rte_ChangeWarningLight(
    VAR(Dio_ChannelType, RTE_APPL_DATA) channelId,
    VAR(Dio_LevelType, RTE_APPL_DATA) level
);

FUNC(Std_ReturnType, RTE_CODE) Rte_ReadControlSignal(
    P2VAR(Rte_ControlDataType, RTE_APPL_DATA, AUTOMATIC) data
);

FUNC(Std_ReturnType, RTE_CODE) Rte_ReadDataControlSignal(
    P2VAR(Rte_ControlDataType, RTE_APPL_DATA, AUTOMATIC) data
);

// Macros calling RTE functions
#define Rte_Run_ChangeSpeedWiper(channelId, dutyCycle) Rte_ChangeSpeedWiper(channelId, dutyCycle)
#define Rte_Run_ChangeWarningLight(channelId, level) Rte_ChangeWarningLight(channelId, level)
#define Rte_Run_ReadControlSignal(data) Rte_ReadControlSignal(data)

// Macros calling SWC functions (no SWC header include needed; uses function names directly)
#define Rte_Run_Swc_ChangeSpeedWiper(channelId, dutyCycle) ChangeSpeedWiper(channelId, dutyCycle)
#define Rte_Run_Swc_ChangeWarningLight(channelId, level) ChangeWarningLight(channelId, level)
#define Rte_Run_Swc_ReadControlSignal(data) ReadControlSignal(data)

#endif /* RTE_ENGINETEMPACTUATOR_H */