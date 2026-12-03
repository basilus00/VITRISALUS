#ifndef ADC_H
#define ADC_H

#include "Compiler.h"    // Include Compiler.h for AUTOSAR macros
#include "Std_Types.h"   // Standard AUTOSAR types
#include "Det.h"         // Development Error Tracer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_RAIN_DENSITY 0U    // Minimum rain density (%)
#define MAX_RAIN_DENSITY 100U  // Maximum rain density (%)

/* STM32F407VGT6 ADC channel type */
typedef VAR(uint8, ADC_VAR) Adc_ChannelType;

/* STM32F407VGT6 ADC configuration structure */
typedef struct {
    VAR(Adc_ChannelType, ADC_VAR) Adc_Channel;     // ADC channel (e.g., ADC1 channel)
    VAR(uint8, ADC_VAR) Adc_Rank;                  // Regular group rank
    VAR(uint8, ADC_VAR) Adc_SamplingTime;          // Sampling time (ADC cycles on STM32F407VGT6)
    VAR(boolean, ADC_VAR) isEnabled;               // Enable/disable flag
} Adc_ConfigType;


/* ADC return status */
#define ADC_OK       E_OK
#define ADC_NOT_OK   E_NOT_OK

FUNC(Std_ReturnType, ADC_CODE) Adc_ReadChannel(
    P2VAR(uint8, ADC_VAR, AUTOMATIC) Adc_Value
);

FUNC(Std_ReturnType, ADC_CODE) Adc_SimulateRainDensity(void);
#endif /* ADC_H */