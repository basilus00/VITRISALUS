#ifndef PWM_H
#define PWM_H

#include "Compiler.h"    // Include Compiler.h
#include "Std_Types.h"   // AUTOSAR standard data types
#include "Det.h"         // Development Error Tracer
#include "Dio.h"

/* Return status codes for Pwm */
#define PWM_OK       E_OK
#define PWM_NOT_OK   E_NOT_OK

/* Error code definitions */
#define PWM_E_PARAM_POINTER    0x01U  // NULL pointer error
#define PWM_E_PARAM_CONFIG     0x02U  // Configuration error
#define PWM_E_NOT_INITIALIZED  0x03U  // Not initialized error
#define PWM_E_PARAM_CHANNEL    0x04U  // Invalid channel error
#define PWM_E_PARAM_DUTYCYCLE  0x05U  // Invalid duty cycle error

/* Pwm configuration structure for STM32F407VGT6 timer PWM output */
typedef struct {
    VAR(Dio_ChannelType, PWM_VAR) channelId;    // PWM channel ID (mapped to STM32F407VGT6 timer CHx / GPIO pin)
    VAR(uint16, PWM_VAR) frequency;             // PWM frequency (Hz, sets STM32 timer ARR/PSC)
    VAR(uint8, PWM_VAR) initialDutyCycle;       // Initial duty cycle (0-100%, sets CCRx)
    VAR(boolean, PWM_VAR) isEnabled;            // Enable/disable flag
} Pwm_ConfigType;

/* Pwm channel type (using Dio_ChannelType) */
typedef VAR(Dio_ChannelType, PWM_VAR) Pwm_ChannelType;

/* Duty cycle range */
#define PWM_DUTY_MIN 0U    // Minimum duty cycle
#define PWM_DUTY_MAX 100U  // Maximum duty cycle

/* Function declarations */
FUNC(void, PWM_CODE) Pwm_Init(
    P2CONST(Pwm_ConfigType, PWM_CONST, AUTOMATIC) config
);

FUNC(Std_ReturnType, PWM_CODE) Pwm_SetDutyCycle(
    VAR(Pwm_ChannelType, PWM_VAR) channelId,
    VAR(uint8, PWM_VAR) dutyCycle
);

FUNC(uint8, PWM_CODE) Pwm_GetDutyCycle(
    VAR(Pwm_ChannelType, PWM_VAR) channelId
);

#endif /* PWM_H */