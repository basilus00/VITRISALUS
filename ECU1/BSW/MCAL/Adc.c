#include "Adc.h"
#include "Compiler.h"
#include <stdio.h>

/* STM32F407VGT6 ADC1 raw conversion register / HAL hook placeholder */
#define STM32F4_ADC1_MAX_RAW_12BIT  4095U

/* Global variable storing latest read rain density (0-100%) */
STATIC VAR(uint8, ADC_VAR) simulated_rain_density = 0U; // Initial rain density value

/* Hardware read helper for STM32F407VGT6 ADC1 (replace body with HAL_ADC_GetValue / LL_ADC_REG_ReadConversionData12) */
static FUNC(Std_ReturnType, ADC_CODE) Adc_HwRead12Bit(
    VAR(uint8, ADC_VAR) channel,
    P2VAR(uint16, ADC_VAR, AUTOMATIC) rawOut
) {
    (void)channel;
    if (rawOut == NULL_PTR) {
        return E_NOT_OK;
    }
    /* Map simulated 0-100% value to 12-bit STM32F407VGT6 scale (0-4095) when running without target ADC ISR */
    *rawOut = (uint16)(((uint32)simulated_rain_density * STM32F4_ADC1_MAX_RAW_12BIT) / 100U);
    return E_OK;
}

/**************************************************************************
- @brief   Reads converted ADC value on the configured rain sensor channel.
- @details Reads a 12-bit sample from the STM32F407VGT6 ADC and scales it to
-          0-100% rain density before storing into Adc_Value.
- @param   Adc_Value Pointer to store the resulting rain density (0-100%).
- @return  Std_ReturnType
-          - E_OK: Success
-          - E_NOT_OK: NULL pointer or read failure
 **************************************************************************/
FUNC(Std_ReturnType, ADC_CODE) Adc_ReadChannel(
    P2VAR(uint8, ADC_VAR, AUTOMATIC) Adc_Value
) {
    uint16 rawAdc = 0U;

    if (Adc_Value == NULL_PTR) {
        printf("Error: Null pointer for Adc_Value\n");
        return E_NOT_OK;
    }

    if (Adc_HwRead12Bit(0U, &rawAdc) != E_OK) {
        return E_NOT_OK;
    }

    if (rawAdc > STM32F4_ADC1_MAX_RAW_12BIT) {
        rawAdc = STM32F4_ADC1_MAX_RAW_12BIT;
    }

    *Adc_Value = (uint8)(((uint32)rawAdc * 100U) / STM32F4_ADC1_MAX_RAW_12BIT);
    return E_OK;
}

/**************************************************************************
- @brief   Updates simulated rain density value for test/bring-up.
- @details Generates a pseudo-random rain density within [MIN_RAIN_DENSITY, MAX_RAIN_DENSITY].
- @return  Std_ReturnType (updated rain density value)
 **************************************************************************/
FUNC(Std_ReturnType, ADC_CODE) Adc_SimulateRainDensity(void) {
    simulated_rain_density = (uint8)(MIN_RAIN_DENSITY + (rand() % (MAX_RAIN_DENSITY - MIN_RAIN_DENSITY + 1)));
    return simulated_rain_density;
}