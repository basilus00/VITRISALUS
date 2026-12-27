#include "IoHwAb_RainSensor.h"
#include "Compiler.h"
#include "Adc.h"

/* Default STM32F407VGT6 rain sensor configuration (e.g., ADC1 channel) */
static const IoHwAb_RainSensorConfigType RainSensor_DefaultConfig = {
    .channel      = 0U,     /* ADC channel mapped to rain sensor pin on STM32F407VGT6 */
    .samplingTime = 84U,    /* ADC sample cycles (e.g., ADC_SAMPLETIME_84CYCLES) */
    .isEnabled    = TRUE
};

/* Reads rain density (0-100%) from STM32F407VGT6 ADC */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_RainSensor_Read(
    P2VAR(uint8, IOHWAB_VAR, AUTOMATIC) rainDensityValue
) {
    uint16 rawAdcValue = 0U;

    if (rainDensityValue == NULL_PTR) {
        Det_ReportError(2, 0, 1, IOHWAB_E_PARAM_POINTER);
        return IOHWAB_NOT_OK;
    }

    if (RainSensor_DefaultConfig.isEnabled == FALSE) {
        Det_ReportError(2, 0, 1, IOHWAB_E_NOT_INITIALIZED);
        return IOHWAB_NOT_OK;
    }

    /* STM32F407VGT6 ADC is 12-bit (0-4095); scale to 0-100% rain density */
    if (Adc_ReadChannel(RainSensor_DefaultConfig.channel, &rawAdcValue) == E_OK) {
        if (rawAdcValue > 4095U) {
            rawAdcValue = 4095U;
        }
        *rainDensityValue = (uint8)((rawAdcValue * 100U) / 4095U);
        return IOHWAB_OK;
    } else {
        Det_ReportError(2, 0, 1, IOHWAB_E_READ_FAILED);
        return IOHWAB_NOT_OK;
    }
}