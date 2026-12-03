#include "RainWiperControl.h"
#include "Dem.h"
#include "HumanInput.h"
#include <stdio.h>

/* Global variables */
static uint8 WiperSpeed = 0;
static uint8 WarningLight = 0;


/*----------------------------------------------------------------------------*/
/* Initialize wiper control component                                         */
/*----------------------------------------------------------------------------*/
FUNC(void, AUTOMATIC) RainWiperControl_Init(void) {
    WiperSpeed = 0;
    WarningLight = 0;
    printf("RainWiperControl: Initialized.\n");
}


/******************************************************************************/  
/* Runnable: CalcWiperSpeed                                                 */
/* Calculates wiper speed based on rain density and user mode                 */  
/******************************************************************************/  
FUNC(Std_ReturnType, AUTOMATIC) CalcWiperSpeed(P2VAR(WiperControlData, AUTOMATIC, RTE_APPL_DATA) data) {
    uint8 rainDensity = 0;
    uint8 userMode = 0;

    /* Read data from RTE */
    if (Rte_Read_RP_RainSensor_RainDensity(&rainDensity) != E_OK) {
        Rte_Call_RainWiperControl_ReportToDem(EVENT_03, DEM_EVENT_STATUS_FAILED);
        Rte_Write_PP_NVBlock_StoreErrorToRTE(B1C11);  // No Rain Sensor Signal
        return E_NOT_OK;
    }

    if (Rte_Read_RP_HumanInput_GetWiperMode(&userMode) != E_OK) {
        return E_NOT_OK;
    }

    /* Store data in structure */
    data->rainDensity = rainDensity;

    /* Calculate wiper speed according to user mode */
    switch (userMode) {
        case WIPER_MODE_OFF:
            WiperSpeed = 0;
            break;
        case WIPER_MODE_AUTO:
            WiperSpeed = (rainDensity >= RAIN_SENSOR_THRESHOLD)
                         ? ((rainDensity / 100.0) * WIPER_SPEED_MAX)
                         : 0;
            break;
        case WIPER_MODE_LOW:
            WiperSpeed = WIPER_SPEED_STEP;
            break;
        case WIPER_MODE_MEDIUM:
            WiperSpeed = WIPER_SPEED_STEP * 2;
            break;
        case WIPER_MODE_HIGH:
            WiperSpeed = WIPER_SPEED_MAX;
            break;
        case WIPER_MODE_CLEAN:
            WiperSpeed = WIPER_SPEED_MAX;
            break;
        default:
            WiperSpeed = 0;
            break;
    }

    /* Warn if heavy rain occurs while wiper mode is OFF */
    WarningLight = (rainDensity > 80 && userMode == WIPER_MODE_OFF) ? 1U : 0U;

    /* Clamp speed to maximum */
    if (WiperSpeed > WIPER_SPEED_MAX) WiperSpeed = WIPER_SPEED_MAX;

    /* Write data to output struct */
    data->wiperSpeed = WiperSpeed;
    data->warningLight = WarningLight;

    /* Write to RTE */
    Rte_Write_PP_RainWiperControl_WiperSpeed(&WiperSpeed);
    Rte_Write_PP_RainWiperControl_WarningLight(&WarningLight);
    return E_OK;
}

/******************************************************************************/  
/* Runnable: SendControlSignal                                                */
/* Sends wiper control signal to ECU_2 via Com                                */  
/******************************************************************************/  
FUNC(Std_ReturnType, AUTOMATIC) SendControlSignal(void) {
    if (Rte_Call_PP_SignalSpeed() == E_OK) {
        return E_OK;
    } else {
        Rte_Call_RainWiperControl_ReportToDem(EVENT_04, DEM_EVENT_STATUS_FAILED);
        Rte_Write_PP_NVBlock_StoreErrorToRTE(U1011);
        return E_NOK;
    }
}