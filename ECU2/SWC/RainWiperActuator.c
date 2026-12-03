#include "RainWiperActuator.h"
#include "Compiler.h"
#include <stdio.h>

/* Global state variables for STM32F407VGT6 wiper actuator SWC */
STATIC VAR(RainWiper_ActuatorConfigType, SWC_VAR) swc_config = {0};
STATIC VAR(uint8, SWC_VAR) is_initialized = 0U;
STATIC VAR(uint8, SWC_VAR) current_rain_density = 0U; /* Simulated rain density */

/* Initializes the SWC */
FUNC(void, SWC_CODE) RainWiperActuator_Init(
    P2CONST(RainWiper_ActuatorConfigType, SWC_CONST, AUTOMATIC) config
) {
    if (config == NULL_PTR) {
        Det_ReportError(14, 0, 0, SWC_E_PARAM_POINTER);
        return;
    }
    if (config->isEnabled) {
        is_initialized = 1U;
        swc_config = *config;
        current_rain_density = 75U;
    } else {
        is_initialized = 0U;
        Det_ReportError(14, 0, 0, SWC_E_PARAM_CONFIG);
    }
}

/* Adjusts wiper speed via STM32F407VGT6 PWM channel duty cycle */
FUNC(Std_ReturnType, SWC_CODE) ChangeSpeedWiper(
    VAR(Pwm_ChannelType, SWC_APPL_DATA) channelId,  // STM32F407VGT6 PWM channel ID
    VAR(uint8, SWC_APPL_DATA) dutyCycle
) {
    if (!is_initialized) {
        Det_ReportError(14, 0, 1, SWC_E_NOT_INITIALIZED);
        return SWC_NOT_OK;
    }
    if (dutyCycle > PWM_DUTY_MAX) {
        Det_ReportError(14, 0, 1, SWC_E_PARAM_DUTYCYCLE);
        return SWC_NOT_OK;
    }
    if (channelId >= 1U) {  // Matches single wiper PWM channel configured in Pwm.c
        Det_ReportError(14, 0, 1, SWC_E_PARAM_CHANNEL);
        return SWC_NOT_OK;
    }
    if (Rte_ChangeSpeedWiper(channelId, dutyCycle) == RTE_OK) {
        // printf("SWC: Changed Wiper Speed on PWM Channel %u to %u%%\n", channelId, dutyCycle);
        return SWC_OK;
    } else {
        Det_ReportError(14, 0, 1, SWC_E_PARAM_DUTYCYCLE);
        return SWC_NOT_OK;
    }
}

/* Controls warning light via STM32F407VGT6 GPIO/DIO channel */
FUNC(Std_ReturnType, SWC_CODE) ChangeWarningLight(
    VAR(Dio_ChannelType, SWC_APPL_DATA) channelId,  // STM32F407VGT6 DIO channel ID (0-15)
    VAR(Dio_LevelType, SWC_APPL_DATA) level
) {
    if (!is_initialized) {
        Det_ReportError(14, 0, 3, SWC_E_NOT_INITIALIZED);
        return SWC_NOT_OK;
    }
    if (level != DIO_LOW && level != DIO_HIGH) {
        Det_ReportError(14, 0, 3, SWC_E_PARAM_LEVEL);
        return SWC_NOT_OK;
    }
    if (channelId >= 16U) {  // Matches 16 STM32F407VGT6 GPIO channels in Dio.c
        Det_ReportError(14, 0, 3, SWC_E_PARAM_CHANNEL);
        return SWC_NOT_OK;
    }
    if (Rte_ChangeWarningLight(channelId, level) == RTE_OK) {
        if (level == DIO_HIGH) {
            Dem_ReportEvent(3, 1);
        }
        printf("SWC: Set Warning Light on Channel %u to %s\n", channelId, (level == DIO_HIGH) ? "ON" : "OFF");
        return SWC_OK;
    } else {
        Det_ReportError(14, 0, 3, SWC_E_PARAM_LEVEL);
        return SWC_NOT_OK;
    }
}

/* Reads control signal */
FUNC(Std_ReturnType, SWC_CODE) ReadControlSignal(
    P2VAR(Rte_ControlDataType, SWC_APPL_DATA, AUTOMATIC) data
) {
    if (data == NULL_PTR) {
        Det_ReportError(14, 0, 4, SWC_E_PARAM_SIGNAL);
        return SWC_NOT_OK;
    }
    if (Rte_ReadControlSignal(data) != RTE_OK) {
        Det_ReportError(14, 0, 4, SWC_E_PARAM_SIGNAL);
        return SWC_NOT_OK;
    }
    current_rain_density = (data->warningStatus == 1) ? 90U : 30U;  /* Simulated rain density */
    return SWC_OK;
}