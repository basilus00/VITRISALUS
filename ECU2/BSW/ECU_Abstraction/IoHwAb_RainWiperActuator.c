#include "IoHwAb_RainWiperActuator.h"
#include "Compiler.h"  // Include Compiler.h
#include "Pwm.h"       // MCAL PWM interface (STM32F407VGT6 general/advanced timers)
#include "Com.h"
#include <stdio.h>

/* Global state variables for STM32F407VGT6 wiper & warning actuator */
STATIC VAR(IoHwAb_RainWiperActuatorConfigType, IOHWAB_VAR) actuator_config = {0};
STATIC VAR(uint8, IOHWAB_VAR) is_initialized = 0U;

/* Initializes the rain wiper actuator on STM32F407VGT6 (PWM timer channel + DIO warning LED) */
FUNC(void, IOHWAB_CODE) IoHwAb_InitRainWiperActuator(
    P2CONST(IoHwAb_RainWiperActuatorConfigType, IOHWAB_CONST, AUTOMATIC) config
) {
    if (config == NULL_PTR) {
        Det_ReportError(12, 0, 0, IOHWAB_ACTUATOR_E_PARAM_POINTER);
        return;
    }

    if (config->isEnabled) {
        is_initialized = 1U;
        actuator_config = *config;

        /* Apply initial PWM duty cycle if a timer channel is configured */
        // printf("IoHwAb (STM32F407VGT6): Wiper Actuator Initialized (Initial Wiper Duty %u%%)\n",
        //        config->initialWiperDuty);
    } else {
        is_initialized = 0U;
        Det_ReportError(12, 0, 0, IOHWAB_ACTUATOR_E_PARAM_CONFIG);
    }
}

/* Adjusts wiper motor speed via STM32F407VGT6 PWM timer channel duty cycle (0-100%) */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ChangeSpeedWiper(
    VAR(Pwm_ChannelType, IOHWAB_VAR) channelId,  // STM32F407VGT6 PWM timer channel ID
    VAR(uint8, IOHWAB_VAR) dutyCycle
) {
    if (!is_initialized) {
        Det_ReportError(12, 0, 1, IOHWAB_ACTUATOR_E_NOT_INITIALIZED);
        return IOHWAB_ACTUATOR_NOT_OK;
    }

    if (dutyCycle < PWM_DUTY_MIN || dutyCycle > PWM_DUTY_MAX) {
        Det_ReportError(12, 0, 1, IOHWAB_ACTUATOR_E_PARAM_DUTYCYCLE);
        return IOHWAB_ACTUATOR_NOT_OK;
    }

    if (Pwm_SetDutyCycle(channelId, dutyCycle) == PWM_OK) {
        // printf("IoHwAb: Changed Wiper Speed on PWM Channel %u to %u%%\n", channelId, dutyCycle);
        return IOHWAB_ACTUATOR_OK;
    } else {
        Det_ReportError(12, 0, 1, IOHWAB_ACTUATOR_E_PARAM_CHANNEL);
        return IOHWAB_ACTUATOR_NOT_OK;
    }
}

/* Changes wiper warning light state via STM32F407VGT6 GPIO (DIO channel) */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ChangeWarningLight(
    VAR(Dio_ChannelType, IOHWAB_VAR) channelId,  // STM32F407VGT6 GPIO/DIO channel ID
    VAR(uint8, IOHWAB_VAR) state
) {
    if (!is_initialized) {
        Det_ReportError(12, 0, 3, IOHWAB_ACTUATOR_E_NOT_INITIALIZED);
        return IOHWAB_ACTUATOR_NOT_OK;
    }

    /* Drive warning light GPIO pin: STD_HIGH (active) or STD_LOW (inactive) */
    Dio_LevelType level = (state == 1U) ? STD_HIGH : STD_LOW;

    /* Write state to DIO channel */
    if (Dio_WriteChannel(channelId, level) == DIO_OK) {
        // printf("IoHwAb: Wiper Warning Light on DIO Channel %u %s\n", channelId, (state == 1U) ? "ON" : "OFF");
        return IOHWAB_ACTUATOR_OK;
    } else {
        Det_ReportError(12, 0, 3, IOHWAB_ACTUATOR_E_PARAM_CHANNEL);
        return IOHWAB_ACTUATOR_NOT_OK;
    }
}

/* Reads control feedback signal from hardware */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_ReadControlSignal(
    P2VAR(uint8, IOHWAB_VAR, AUTOMATIC) signal
) {
    if (!is_initialized) {
        Det_ReportError(12, 0, 4, IOHWAB_ACTUATOR_E_NOT_INITIALIZED);
        return IOHWAB_ACTUATOR_NOT_OK;
    }

    if (signal == NULL_PTR) {
        Det_ReportError(12, 0, 4, IOHWAB_ACTUATOR_E_PARAM_POINTER);
        return IOHWAB_ACTUATOR_NOT_OK;
    }

    /* Simulated control signal (replace with STM32F407VGT6 timer/ADC/GPIO feedback read if needed) */
    *signal = 50U; // Simulated value (0-100%)
    // printf("IoHwAb: Read Control Signal = %u%%\n", *signal);
    return IOHWAB_ACTUATOR_OK;
}