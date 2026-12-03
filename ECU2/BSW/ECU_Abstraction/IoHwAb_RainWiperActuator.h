#ifndef IOHWAB_RAINWIPERACTUATOR_H
#define IOHWAB_RAINWIPERACTUATOR_H

#include "Compiler.h"    // Include Compiler.h
#include "Std_Types.h"   // AUTOSAR standard data types
#include "Det.h"         // Development error tracer
#include "Pwm.h"         // MCAL PWM interface (STM32F407VGT6 timer PWM for wiper motor)
#include "Dio.h"         // MCAL DIO interface (STM32F407VGT6 GPIO for warning light)

#define IOHWAB_ACTUATOR_OK       E_OK
#define IOHWAB_ACTUATOR_NOT_OK   E_NOT_OK

/* Error code definitions */
#define IOHWAB_ACTUATOR_E_PARAM_POINTER    0x01U  // NULL pointer error
#define IOHWAB_ACTUATOR_E_PARAM_CONFIG     0x02U  // Configuration error
#define IOHWAB_ACTUATOR_E_NOT_INITIALIZED  0x03U  // Not initialized error
#define IOHWAB_ACTUATOR_E_PARAM_DUTYCYCLE  0x04U  // Invalid duty cycle error
#define IOHWAB_ACTUATOR_E_PARAM_STATE      0x05U  // Invalid state error
#define IOHWAB_ACTUATOR_E_PARAM_CHANNEL    0x06U  // Invalid channelId error

/* Configuration structure for STM32F407VGT6 rain wiper actuator */
typedef struct {
    VAR(uint8, IOHWAB_VAR) initialWiperDuty;    // Initial wiper PWM duty cycle (0-100%)
    VAR(boolean, IOHWAB_VAR) isEnabled;         // Enable/disable flag
} IoHwAb_RainWiperActuatorConfigType;

/* Function declarations */
FUNC(void, IOHWAB_CODE) IoHwAb_InitRainWiperActuator(
    P2CONST(IoHwAb_RainWiperActuatorConfigType, IOHWAB_CONST, AUTOMATIC) config
);

// Control functions taking STM32F407VGT6 PWM / DIO channel IDs
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ChangeSpeedWiper(
    VAR(Pwm_ChannelType, IOHWAB_VAR) channelId,  // PWM channel ID
    VAR(uint8, IOHWAB_VAR) dutyCycle
);

FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ChangeWarningLight(
    VAR(Dio_ChannelType, IOHWAB_VAR) channelId,  // DIO channel ID
    VAR(uint8, IOHWAB_VAR) state
);

FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ReadControlSignal(
    P2VAR(uint8, IOHWAB_VAR, AUTOMATIC) signal
);

#endif /* IOHWAB_ENGINETEMPACTUATOR_H */