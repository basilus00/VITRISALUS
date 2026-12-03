#include "Dio.h"
#include "Compiler.h"  // Include Compiler.h
#include <stdio.h>

/* STM32F407VGT6 supports GPIO ports A-I (up to 16 pins per port; 16 channels modeled here) */
#define STM32F4_DIO_MAX_CHANNELS  16U

/* Global state variables for STM32F407VGT6 GPIO/DIO channels */
STATIC VAR(uint8, DIO_VAR) dio_channels[STM32F4_DIO_MAX_CHANNELS] = {DIO_LOW}; // Default LOW
STATIC VAR(uint8, DIO_VAR) is_initialized = 0U;                                // Initialization state

/* Initializes the Dio module for STM32F407VGT6 GPIO pins */
FUNC(void, DIO_CODE) Dio_Init(
    P2CONST(Dio_ConfigType, DIO_CONST, AUTOMATIC) config
) {
    if (config == NULL_PTR) {
        Det_ReportError(10, 0, 0, DIO_E_PARAM_POINTER);
        return;
    }

    if (config->isEnabled) {
        is_initialized = 1U;
        if (config->channelId < STM32F4_DIO_MAX_CHANNELS) {
            /* Enable RCC AHB1 peripheral clock and configure GPIO mode (input/output, 3.3V logic) */
            dio_channels[config->channelId] = config->isOutput ? DIO_LOW : DIO_HIGH;
            printf("Dio (STM32F407VGT6): Initialized Channel %u (Output: %u)\n",
                   config->channelId, config->isOutput);
        } else {
            Det_ReportError(10, 0, 0, DIO_E_PARAM_CHANNEL);
        }
    } else {
        is_initialized = 0U;
        Det_ReportError(10, 0, 0, DIO_E_PARAM_CONFIG);
    }
}

/* Reads logic level from an STM32F407VGT6 GPIO/DIO channel */
FUNC(Dio_LevelType, DIO_CODE) Dio_ReadChannel(
    VAR(Dio_ChannelType, DIO_VAR) channelId
) {
    if (!is_initialized) {
        Det_ReportError(10, 0, 1, DIO_E_NOT_INITIALIZED);
        return DIO_LOW; // Default value on error
    }

    if (channelId >= STM32F4_DIO_MAX_CHANNELS) {
        Det_ReportError(10, 0, 1, DIO_E_PARAM_CHANNEL);
        return DIO_LOW;
    }

    /* Read STM32F407VGT6 GPIOx->IDR / HAL_GPIO_ReadPin here when mapped to target port/pin */
    printf("Dio: Read Channel %u = %u\n", channelId, dio_channels[channelId]);
    return (Dio_LevelType)dio_channels[channelId];
}

/* Writes logic level (3.3V HIGH / 0V LOW) to an STM32F407VGT6 GPIO/DIO channel */
FUNC(Std_ReturnType, DIO_CODE) Dio_WriteChannel(
    VAR(Dio_ChannelType, DIO_VAR) channelId,
    VAR(Dio_LevelType, DIO_VAR) level
) {
    if (!is_initialized) {
        Det_ReportError(10, 0, 2, DIO_E_NOT_INITIALIZED);
        return DIO_NOT_OK;
    }

    if (channelId >= STM32F4_DIO_MAX_CHANNELS) {
        Det_ReportError(10, 0, 2, DIO_E_PARAM_CHANNEL);
        return DIO_NOT_OK;
    }

    if (level != DIO_LOW && level != DIO_HIGH) {
        Det_ReportError(10, 0, 2, DIO_E_PARAM_LEVEL);
        return DIO_NOT_OK;
    }

    /* Write STM32F407VGT6 GPIOx->BSRR / HAL_GPIO_WritePin here when mapped to target port/pin */
    dio_channels[channelId] = (uint8)level;
    printf("Dio: Wrote Channel %u = %u\n", channelId, level);
    return DIO_OK;
}

/* Test main function */
#ifdef TEST_DIO
FUNC(int, DIO_CODE) main(void) {
    VAR(Dio_ConfigType, AUTOMATIC) config = {0U, 1U, 1U}; // Channel 0, Output, enabled
    VAR(Dio_LevelType, AUTOMATIC) level;

    Dio_Init(&config);

    // Read channel state
    level = Dio_ReadChannel(0U);
    printf("Channel 0 State = %u\n", level);

    // Write HIGH to channel 0
    if (Dio_WriteChannel(0U, DIO_HIGH) == DIO_OK) {
        printf("Channel 0 set to HIGH successfully\n");
    }

    // Read back state
    level = Dio_ReadChannel(0U);
    printf("Updated Channel 0 State = %u\n", level);

    return 0;
}
#endif