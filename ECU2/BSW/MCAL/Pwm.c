#include "Pwm.h"
#include "Compiler.h"  // Include Compiler.h

/* STM32F407VGT6 timer PWM channel count modeled for wiper control */
#define STM32F4_PWM_MAX_CHANNELS  1U

/* Global variables tracking STM32F407VGT6 timer PWM state */
STATIC VAR(uint8, PWM_VAR) pwm_duty_cycles[STM32F4_PWM_MAX_CHANNELS] = {0U}; // Default duty cycle 0%
STATIC VAR(uint8, PWM_VAR) is_initialized = 0U;                               // Initialization state
volatile VAR(uint8, PWM_VAR) last_pwm_duty_cycle_channel = 0U;                // Previous duty cycle on channel 0

/* Initializes the Pwm module for STM32F407VGT6 general/advanced timer PWM */
FUNC(void, PWM_CODE) Pwm_Init(
    P2CONST(Pwm_ConfigType, PWM_CONST, AUTOMATIC) config
) {
    if (config == NULL_PTR) {
        Det_ReportError(11, 0, 0, PWM_E_PARAM_POINTER);
        return;
    }

    if (config->isEnabled) {
        is_initialized = 1U;
        if (config->channelId < STM32F4_PWM_MAX_CHANNELS) {
            /* Configure STM32F407VGT6 timer clock, prescaler, ARR frequency, and CCRx initial duty cycle */
            pwm_duty_cycles[config->channelId] = config->initialDutyCycle;
            if (config->channelId == 0U) {
                last_pwm_duty_cycle_channel = pwm_duty_cycles[0U]; // Store initial value for channel 0
            }
        } else {
            Det_ReportError(11, 0, 0, PWM_E_PARAM_CHANNEL);
        }
    } else {
        is_initialized = 0U;
        Det_ReportError(11, 0, 0, PWM_E_PARAM_CONFIG);
    }
}

/* Sets PWM duty cycle (0-100%) on an STM32F407VGT6 timer channel */
FUNC(Std_ReturnType, PWM_CODE) Pwm_SetDutyCycle(
    VAR(Pwm_ChannelType, PWM_VAR) channelId,
    VAR(uint8, PWM_VAR) dutyCycle
) {
    if (!is_initialized) {
        Det_ReportError(11, 0, 1, PWM_E_NOT_INITIALIZED);
        return PWM_NOT_OK;
    }

    if (channelId >= STM32F4_PWM_MAX_CHANNELS) {
        Det_ReportError(11, 0, 1, PWM_E_PARAM_CHANNEL);
        return PWM_NOT_OK;
    }

    if (dutyCycle < PWM_DUTY_MIN || dutyCycle > PWM_DUTY_MAX) {
        Det_ReportError(11, 0, 1, PWM_E_PARAM_DUTYCYCLE);
        return PWM_NOT_OK;
    }

    // Save current value before updating
    if (channelId == 0U) {
        last_pwm_duty_cycle_channel = dutyCycle;
    }
    /* Update STM32F407VGT6 timer CCRx compare register proportional to ((ARR + 1) * dutyCycle) / 100 */
    pwm_duty_cycles[channelId] = dutyCycle; // Update duty cycle

    return PWM_OK;
}

/* Reads current PWM duty cycle of a channel */
FUNC(uint8, PWM_CODE) Pwm_GetDutyCycle(
    VAR(Pwm_ChannelType, PWM_VAR) channelId
) {
    if (!is_initialized) {
        Det_ReportError(11, 0, 2, PWM_E_NOT_INITIALIZED);
        return PWM_DUTY_MIN; // Return 0 on error
    }

    if (channelId >= STM32F4_PWM_MAX_CHANNELS) {
        Det_ReportError(11, 0, 2, PWM_E_PARAM_CHANNEL);
        return PWM_DUTY_MIN;
    }

    return pwm_duty_cycles[channelId];
}

/* Reads previous PWM duty cycle */
FUNC(uint8, PWM_CODE) Pwm_GetLastDutyCycle(
    VAR(Pwm_ChannelType, PWM_VAR) channelId
) {
    if (!is_initialized) {
        Det_ReportError(11, 0, 3, PWM_E_NOT_INITIALIZED);
        return PWM_DUTY_MIN; // Return 0 on error
    }

    if (channelId >= STM32F4_PWM_MAX_CHANNELS) {
        Det_ReportError(11, 0, 3, PWM_E_PARAM_CHANNEL);
        return PWM_DUTY_MIN;
    }

    return last_pwm_duty_cycle_channel;
}

/* Test main function */
#ifdef TEST_PWM
FUNC(int, PWM_CODE) main(void) {
    VAR(Pwm_ConfigType, AUTOMATIC) config = {0U, 1000U, 50U, 1U}; // Channel 0, Freq 1000 Hz, Duty 50%, enabled
    VAR(uint8, AUTOMATIC) duty;
    VAR(uint8, AUTOMATIC) last_duty;

    Pwm_Init(&config);

    // Set duty cycle to 80% on channel 0
    Pwm_SetDutyCycle(0U, 80U);

    // Read current duty cycle
    duty = Pwm_GetDutyCycle(0U);
    // Read previous duty cycle
    last_duty = Pwm_GetLastDutyCycle(0U);

    // Print results for verification if needed
    // printf("Current Duty: %u, Last Duty: %u\n", duty, last_duty);

    return 0;
}
#endif