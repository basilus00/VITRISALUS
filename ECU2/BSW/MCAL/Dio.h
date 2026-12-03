#ifndef DIO_H
#define DIO_H

#include "Compiler.h"    // Include Compiler.h
#include "Std_Types.h"   // AUTOSAR standard data types
#include "Det.h"         // Development Error Tracer

/* Return status codes for Dio */
#define DIO_OK       E_OK
#define DIO_NOT_OK   E_NOT_OK

/* Error code definitions */
#define DIO_E_PARAM_POINTER    0x01U  // NULL pointer error
#define DIO_E_PARAM_CONFIG     0x02U  // Configuration error
#define DIO_E_NOT_INITIALIZED  0x03U  // Not initialized error
#define DIO_E_PARAM_CHANNEL    0x04U  // Invalid channel error
#define DIO_E_PARAM_LEVEL      0x05U  // Invalid signal level error

/* Dio configuration structure for STM32F407VGT6 GPIO */
typedef struct {
    VAR(uint8, DIO_VAR) channelId;    // I/O channel ID (mapped to STM32F407VGT6 GPIO port/pin)
    VAR(boolean, DIO_VAR) isOutput;   // Output if TRUE, input if FALSE
    VAR(boolean, DIO_VAR) isEnabled;  // Enable/disable flag
} Dio_ConfigType;

/* Dio channel type */
typedef VAR(uint8, DIO_VAR) Dio_ChannelType;

/* Logic signal levels (3.3V nominal on STM32F407VGT6) */
typedef enum {
    DIO_LOW  = 0U,  // Low level (0V)
    DIO_HIGH = 1U   // High level (3.3V)
} Dio_LevelType;

/* Function declarations */
FUNC(void, DIO_CODE) Dio_Init(
    P2CONST(Dio_ConfigType, DIO_CONST, AUTOMATIC) config
);

FUNC(Dio_LevelType, DIO_CODE) Dio_ReadChannel(
    VAR(Dio_ChannelType, DIO_VAR) channelId
);

FUNC(Std_ReturnType, DIO_CODE) Dio_WriteChannel(
    VAR(Dio_ChannelType, DIO_VAR) channelId,
    VAR(Dio_LevelType, DIO_VAR) level
);

#endif /* DIO_H */