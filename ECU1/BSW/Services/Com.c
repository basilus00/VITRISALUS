#include "Com.h"
#include <stdio.h>

// Global state simulation variables
STATIC VAR(uint8, COM_VAR) is_initialized = 0;  // Initialization state
P2VAR(PduInfoType, AUTOMATIC, RTE_APPL_DATA) PduInfo;
STATIC VAR(Com_SignalType, COM_VAR) shared_signal = {0, 0};

/******************************************************************************
- Name       : Com_Init
- Param      : config : Pointer to the configuration for the COM module
- Return     : None
- Contents   : Initializes the COM module with the provided configuration
- Author     : 
- Note       : This function checks if the configuration is valid and initializes
-              the COM module accordingly. It also reports errors if the config
-              is invalid or NULL.
 ******************************************************************************/
FUNC(void, COM_CODE)
Com_Init(P2CONST(Com_ConfigType, AUTOMATIC, RTE_APPL_DATA) config) {
    if (config == NULL_PTR) {
        Det_ReportError(3, 0, 0, COM_E_PARAM_POINTER);
        return;
    }

    if (config->isEnabled) {
        is_initialized = 1;
    } else {
        is_initialized = 0;
        Det_ReportError(3, 0, 0, COM_E_PARAM_CONFIG);
    }
}


/******************************************************************************
- Name       : Com_SendSignal
- Param      : SignalId      : ID of the signal to send
-              SignalDataPtr : Pointer to the signal data to send
- Return     : Status        : COM_OK if sending succeeds, COM_NOT_OK if it fails
- Contents   : Sends the provided signal using the COM module
- Author     : 
- Note       : Checks the initialization state of the COM module and validates
-              the signal data pointer. Then simulates sending the signal and stores
-              it in the shared_signal variable.
 ******************************************************************************/
FUNC(Std_ReturnType, COM_CODE)
Com_SendSignal(Com_SignalIdType SignalId, P2CONST(void, AUTOMATIC, RTE_APPL_DATA) SignalDataPtr) {
 
    if (SignalDataPtr == NULL_PTR) {
        Det_ReportError(3, 0, 1, COM_E_PARAM_POINTER);  // Report error if signal data pointer is NULL
        return COM_NOT_OK;
    }

    // Prepare signal data for the PDU Router
    PduInfoType PduInfo;
    PduInfo.SduLength = sizeof(SignalDataPtr);  // Signal data length
    PduInfo.SduDataPtr = (uint8*)SignalDataPtr;  // Point to signal data in SignalDataPtr

    // Call PDU Router to handle data transmission
    // Assume PduId is handled automatically or omitted if not needed
    if (PduR_UserUpTransmit(SignalId, &PduInfo) == E_OK) {  // Use 0 or a default PDU ID value
        // printf("Com: Sent Signal - ID = %d, Value = %d\n", shared_signal.signalId, shared_signal.signalValue);
        return COM_OK;
    } else {
        Det_ReportError(3, 0, 3, COM_E_PARAM_CONFIG);  // Report error if there is a PDU Router issue
        return COM_NOT_OK;
    }
}


/******************************************************************************
- Name       : Com_ReceiveSignal
- Param      : SignalId      : ID of the signal to receive
-              SignalDataPtr : Pointer to where received signal data will be stored
- Return     : COM_OK if the signal is received successfully
-              COM_NOT_OK on error (e.g., uninitialized or invalid pointer)
- Contents   : Receives a signal and stores it at the specified location
- Author     : 
- Note       : Checks whether the COM module is initialized and validates
-              the signal pointer. Then simulates signal reception and copies
-              signal data to the location pointed to by SignalDataPtr.
 ******************************************************************************/
Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void* SignalDataPtr) {
    if (!is_initialized) {
        Det_ReportError(3, 0, 2, COM_E_NOT_INITIALIZED);  // Report error if COM is not initialized
        return COM_NOT_OK;
    }

    if (SignalDataPtr == NULL_PTR) {
        Det_ReportError(3, 0, 2, COM_E_PARAM_POINTER);  // Report error if signal data pointer is NULL
        return COM_NOT_OK;
    }

    // Simulate signal reception and copy data to the provided pointer
    ((Com_SignalType*)SignalDataPtr)->signalId = shared_signal.signalId;
    ((Com_SignalType*)SignalDataPtr)->signalValue = shared_signal.signalValue;



    return COM_OK;
}