#ifndef IOHWAB_RAINSENSOR_H
#define IOHWAB_RAINSENSOR_H

#include "Compiler.h"    // Include Compiler.h
#include "Std_Types.h"   // AUTOSAR standard data types
#include "Det.h"         // Development error tracer

/* IoHwAb return status */
#define IOHWAB_OK       E_OK
#define IOHWAB_NOT_OK   E_NOT_OK

/* Error code definitions */
#define IOHWAB_E_PARAM_POINTER    0x01U  // NULL pointer error
#define IOHWAB_E_PARAM_CONFIG     0x02U  // Configuration error
#define IOHWAB_E_NOT_INITIALIZED  0x03U  // Not initialized error
#define IOHWAB_E_READ_FAILED      0x04U  // Read error

/* Configuration structure for the rain sensor (STM32F407VGT6 ADC) */
typedef struct {
    VAR(uint8, IOHWAB_VAR) channel;         // ADC channel number
    VAR(uint8, IOHWAB_VAR) samplingTime;    // ADC sampling time setting
    VAR(boolean, IOHWAB_VAR) isEnabled;     // Enable/disable flag
} IoHwAb_RainSensorConfigType;

FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_RainSensor_Read(
    P2VAR(uint8, IOHWAB_VAR, AUTOMATIC) rainDensity
);

#endif /* IOHWAB_RAINSENSOR_H */