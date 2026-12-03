/*----------------------------------------------------------------------------*/  
/* Include headers                                                            */  
/*----------------------------------------------------------------------------*/  
#include "Rte_RainWiperControl.h"
#include "Rte_RainSensor.h"
#include "Rte_NVBlock.h"
#include "HumanInput.h"
#include "RainWiperControl.h"
#include <stdio.h>
#include "Rte_HumanInput.h"

#define RTE_START_SEC_VAR
/*----------------------------------------------------------------------------*/
/* Global variables storing wiper control data                                */
/*----------------------------------------------------------------------------*/
uint8 WiperSpeed = 0;           /* Wiper speed */
uint8 WarningLight = 0;        /* Warning indicator when heavy rain occurs with wipers off */

#define RTE_STOP_SEC_VAR

#define RTE_START_SEC_CODE

/******************************************************************************/  
/* API: Rte_Read_RP_RainSensor_RainDensity                                    */
/* Read rain density value from RainSensor SWC                                */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Read_RP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity) {
    if (rainDensity == NULL_PTR) {
        return E_NOT_OK;
    }

    *rainDensity = RainDensity;  /* Read directly from RainDensity */
    return E_OK;
}

/******************************************************************************/  
/* API: Rte_Write_PP_RainWiperControl_WiperSpeed                              */
/* Write wiper speed to control Actuator SWC                                  */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Write_PP_RainWiperControl_WiperSpeed(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) wiperSpeed) {
    if (wiperSpeed == NULL_PTR) {
        return E_NOT_OK;
    }
    WiperSpeed = *wiperSpeed;

    return E_OK;
}

/******************************************************************************/  
/* API: Rte_Write_PP_RainWiperControl_WarningLight                            */
/* Write warning signal when wipers are off during heavy rain                 */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Write_PP_RainWiperControl_WarningLight(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) warningLight) {
    if (warningLight == NULL_PTR) {
        return E_NOT_OK;
    }

    WarningLight = *warningLight;
    return E_OK;
}

/******************************************************************************/  
/* API: Rte_Write_PP_NVBlock_StoreErrorToRTE                                  */
/* Write error data to RTE                                                    */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Write_PP_NVBlock_StoreErrorToRTE(VAR(uint16, AUTOMATIC) errorData) {
    StoredErrorCode = errorData;
    return E_OK;
}

FUNC(Std_ReturnType, RTE_CODE)
Rte_Call_RainWiperControl_ReportToDem(VAR(uint16, AUTOMATIC) EventId,
                                         VAR(uint8, AUTOMATIC) EventStatus){
    Dem_SetEventStatus(EventId, EventStatus);
	return E_OK;																					 
}

/******************************************************************************/  
/* API: Rte_Read_RP_HumanInput_GetWiperMode                                   */
/* Read user input signal from RTE                                            */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Read_RP_HumanInput_GetWiperMode(P2VAR(WiperModeType, AUTOMATIC, RTE_APPL_DATA) userMode) {
    if (userMode == NULL_PTR ) {
        return E_NOT_OK;  // Check for NULL pointer
    }

    // Return user input signal
    *userMode = HumanInput_WiperMode;
   
    return E_OK;
}

FUNC(Std_ReturnType, RTE_CODE)
Rte_Call_EngineTemperatureControl_ReportToDem(VAR(uint16, AUTOMATIC) EventId,
                                         VAR(uint8, AUTOMATIC) EventStatus){
    Dem_SetEventStatus(EventId, EventStatus);
	return E_OK;																					 
}



/******************************************************************************/
/* API: Rte_Read_PP_RainWiperControl_WiperSpeed                               */
/* Read wiper speed from Actuator SWC                                         */
/******************************************************************************/
FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_PP_RainWiperControl_WiperSpeed(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) wiperSpeed) {
    /* Validate input pointer */
    if (wiperSpeed == NULL_PTR) {
        return E_NOT_OK;
    }

    /* Copy WiperSpeed into output parameter */
    
    *wiperSpeed = WiperSpeed; 

    return E_OK;
}


/******************************************************************************/
/* API: Rte_Read_RP_RainWiperControl_WarningLight                             */
/* Read warning light signal from Actuator SWC                                */
/******************************************************************************/
FUNC(Std_ReturnType, RTE_CODE)
Rte_Read_RP_RainWiperControl_WarningLight(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) warningLight) {
    /* Validate input pointer */
    if (warningLight == NULL_PTR) {
        return E_NOT_OK;
    }

    /* Copy WarningLight into output parameter */
    *warningLight = WarningLight;

    return E_OK;
}

FUNC(Std_ReturnType, RTE_CODE) Rte_Call_PP_SignalSpeed(void) {
    CombinedSignalDataType combinedData;
    Com_SignalIdType signalId = 1;
    Std_ReturnType status;

    // Read values from RTE
    status = Rte_Read_PP_RainWiperControl_WiperSpeed(&combinedData.WiperSpeed);
    if (status != E_OK) {
        return E_NOT_OK;
    }

    status = Rte_Read_RP_RainWiperControl_WarningLight(&combinedData.warningLight);
    if (status != E_OK) {
        return E_NOT_OK;
    }

    // Call Com_SendSignal to transmit data
    if (Com_SendSignal(signalId, (const void*)&combinedData) == COM_OK) {
        // printf("Rte_Call_PP_SignalSpeed: Sent Combined Signal - FanSpeed = %d, PumpSpeed = %d, WarningStatus = %d\n", 
        //        combinedData.FanSpeed, combinedData.PumpSpeed, combinedData.warningStatus);
        return E_OK;
    } else {
        // printf("Rte_Call_PP_SignalSpeed: Failed to send Combined Signal.\n");
        return E_NOT_OK;
    }
}
/*----------------------------------------------------------------------------*/  
/* Runnable API Implementations (Called by Application)                       */  
/*----------------------------------------------------------------------------*/  

FUNC(void, RTE_CODE) Rte_Call_PP_CalcWiperSpeed(WiperControlData* data) {
	CalcWiperSpeed(data);
}

FUNC(void, RTE_CODE) Rte_Call_PP_SendControlSignal(void) {
    SendControlSignal();
}

#define RTE_STOP_SEC_CODE
/* End of Rte_RainWiperControl.c */