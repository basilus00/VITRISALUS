#ifndef RAIN_WIPER_ACTUATOR_H
#define RAIN_WIPER_ACTUATOR_H

#include "Compiler.h"
#include "Std_Types.h"
#include "Det.h"
#include "Rte_RainWiperActuator.h"  /* RTE interface */

#define SWC_OK       E_OK
#define SWC_NOT_OK   E_NOT_OK

#define SWC_E_PARAM_POINTER    0x01U
#define SWC_E_PARAM_CONFIG     0x02U
#define SWC_E_NOT_INITIALIZED  0x03U
#define SWC_E_PARAM_DUTYCYCLE  0x04U
#define SWC_E_PARAM_LEVEL      0x05U
#define SWC_E_PARAM_SIGNAL     0x06U
#define SWC_E_PARAM_CHANNEL    0x07U  // Invalid channelId error code

typedef struct {
    VAR(uint8, AUTOMATIC) wiperSpeed;
    VAR(uint8, AUTOMATIC) warningLight;
} RainWiper_ControlDataType;

typedef struct {
    VAR(boolean, SWC_VAR) isEnabled;
    VAR(uint8, SWC_VAR) rainDensityThreshold;
} RainWiper_ActuatorConfigType;

FUNC(void, SWC_CODE) RainWiperActuator_Init(
    P2CONST(RainWiper_ActuatorConfigType, SWC_CONST, AUTOMATIC) config
);

// Control functions with STM32F407VGT6 PWM / DIO channelId parameter
FUNC(Std_ReturnType, SWC_CODE) ChangeSpeedWiper(
    VAR(Pwm_ChannelType, SWC_APPL_DATA) channelId,  // PWM channel ID
    VAR(uint8, SWC_APPL_DATA) dutyCycle
);


FUNC(Std_ReturnType, SWC_CODE) ChangeWarningLight(
    VAR(Dio_ChannelType, SWC_APPL_DATA) channelId,  // DIO channel ID
    VAR(Dio_LevelType, SWC_APPL_DATA) level
);

FUNC(Std_ReturnType, SWC_CODE) ReadControlSignal(
    P2VAR(RainWiper_ActuatorConfigType, SWC_APPL_DATA, AUTOMATIC) data
);

// Updated macros passing channelId
#define Swc_Run_ChangeSpeedWiper(channelId, dutyCycle) \
    ChangeSpeedWiper(channelId, dutyCycle)

#define Swc_Run_ChangeWarningLight(channelId, level) \
    ChangeWarningLight(channelId, level)

#define Swc_Run_ReadControlSignal(data) \
    ReadControlSignal(data)

#endif