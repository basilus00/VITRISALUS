#include "Rte_RainWiperActuator.h"
#include "Det.h"

#define RTE_OK     E_OK
#define RTE_NOT_OK E_NOT_OK

#define RTE_E_PARAM_POINTER 0x01U

volatile VAR(uint8, RTE_VAR) Rte_WiperSpeed = 0;      /* Wiper speed */
volatile VAR(uint8, RTE_VAR) Rte_WarningLight = 0;  /* Warning light state */

FUNC(void, RTE_CODE) Rte_InitRainWiperActuator(
    P2CONST(Rte_RainWiperActuatorConfigType, RTE_CONST, AUTOMATIC) config
) {
    IoHwAb_InitRainWiperActuator(config);
}

FUNC(Std_ReturnType, RTE_CODE) Rte_ReadControlSignal(
    P2VAR(Rte_ControlDataType, RTE_APPL_DATA, AUTOMATIC) data
) {
    if (data == NULL_PTR) {
        Det_ReportError(13, 0, 4, RTE_E_PARAM_POINTER);
        return RTE_NOT_OK;
    }

    Com_SignalType signalData;
    Com_SignalIdType signalId = 1;

    if (Com_ReceiveSignal(signalId, &signalData) != COM_OK) {
        Det_ReportError(13, 0, 4, RTE_E_PARAM_POINTER);
        return RTE_NOT_OK;
    }

    Rte_WiperSpeed = signalData.wiperSpeed;
    Rte_WarningLight = signalData.warningLight;

    data->wiperSpeed = Rte_WiperSpeed;
    data->warningLight = Rte_WarningLight;

    return RTE_OK;
}

/* Adjust wiper speed */
FUNC(Std_ReturnType, RTE_CODE) Rte_ChangeSpeedWiper(
    VAR(Pwm_ChannelType, RTE_APPL_DATA) channelId,  // PWM channel ID
    VAR(uint8, RTE_APPL_DATA) dutyCycle
) {
    return IoHwAb_ChangeSpeedWiper(channelId, dutyCycle);  // Pass channelId down to IoHwAb
}

/* Control warning light */
FUNC(Std_ReturnType, RTE_CODE) Rte_ChangeWarningLight(
    VAR(Dio_ChannelType, RTE_APPL_DATA) channelId,  // DIO channel ID
    VAR(Dio_LevelType, RTE_APPL_DATA) level
) {
    return IoHwAb_ChangeWarningLight(channelId, level);  // Pass channelId down to IoHwAb
}

FUNC(Std_ReturnType, RTE_CODE) Rte_ReadDataControlSignal(
    P2VAR(Rte_ControlDataType, RTE_APPL_DATA, AUTOMATIC) data
) {
    if (data == NULL_PTR) {
        Det_ReportError(13, 0, 5, RTE_E_PARAM_POINTER);
        return RTE_NOT_OK;
    }

    data->wiperSpeed = Rte_WiperSpeed;
    data->warningLight = Rte_WarningLight;

    return RTE_OK;
}