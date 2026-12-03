#include "PDU_R.h"
#include "Det.h"
#include "CanIf.h"
#include <stdio.h>

/* Global variable managing PduR state */
STATIC VAR(PduR_StateType,PDUR_VAR) PduR_State = PDUR_UNINIT;
STATIC VAR(PduR_PBConfigType,PDUR_VAR) PduR_Config;


/******************************************************************************
- Name       : PduR_Init
- Param      : ConfigPtr : Pointer to PDU Router configuration
- Return     : None
- Contents   : Initializes PDU Router with the provided configuration
- Author     : 
- Note       : Checks configuration validity and initializes PDU Router.
-              Reports an error if the configuration is invalid or NULL.
 ******************************************************************************/
FUNC(void, PDUR_CODE)
PduR_Init(P2CONST(PduR_PBConfigType, AUTOMATIC, RTE_APPL_DATA) ConfigPtr) {
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(1, 0, 0, PDUR_E_PARAM_POINTER);  // Report error if config pointer is NULL
        return;
    }
    
    PduR_Config = *ConfigPtr;  // Assign configuration to global variable PduR_Config
    PduR_State = PDUR_INIT;    // Set PDU Router state to initialized
    
    // printf("PduR: Initialized with %d instances\n", PduR_Config.MaxPduRouterInstances);
}


/******************************************************************************
- Name       : PduR_GetVersionInfo
- Param      : versioninfo : Pointer to version info structure to populate
- Return     : None
- Contents   : Retrieves PDU Router version information
- Author     : 
- Note       : Populates version information including vendor ID, module ID,
-              and version details.
 ******************************************************************************/
FUNC(void, PDUR_CODE)
PduR_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, RTE_APPL_DATA) versioninfo) {
    if (versioninfo == NULL_PTR) {
        Det_ReportError(1, 0, 1, PDUR_E_PARAM_POINTER);
        return;
    }

    versioninfo->vendorID = 1;
    versioninfo->moduleID = 2;
    versioninfo->sw_major_version = 1;
    versioninfo->sw_minor_version = 0;
    versioninfo->sw_patch_version = 0;
}

/*************************************************************************************
- Function   : PduR_UserUpTransmit
- Param      : TxPduId    - Identifier of the PDU to transmit
-              PduInfoPtr - Pointer to PDU data and metadata
- Return     : Status     - E_OK if transmission request is accepted,
-                           E_NOT_OK if rejected
- Contents   : Requests PDU transmission through the PDU Router
- Author     : 
- Note       : Checks whether PDU Router is initialized and PDU info is valid,
-              then forwards the PDU transmission request.
 *************************************************************************************/

FUNC(Std_ReturnType, PDUR_CODE)
PduR_UserUpTransmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, RTE_APPL_DATA) PduInfoPtr) {
    // Check if PDU Router is initialized
    if (PduR_State != PDUR_INIT) {
        Det_ReportError(1, 0, 2, PDUR_E_NOT_INITIALIZED); // Report error if PDU Router is not initialized
        return E_NOT_OK;
    }

    // Check if PDU pointer is valid
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(1, 0, 2, PDUR_E_PARAM_POINTER); // Report error if PDU pointer is NULL
        return E_NOT_OK;
    }

    // Simulate PDU transmission through PDU Router
    // printf("PduR: Transmitting PDU ID %d with length %d\n", TxPduId, PduInfoPtr->SduLength);

    // Extract PDU info such as ID, length, and data
    PduIdType pduId = TxPduId;  // PDU ID
    uint8* pduData = PduInfoPtr->SduDataPtr;  // PDU data
    uint8 pduLength = PduInfoPtr->SduLength;  // PDU length

    // Transmit PDU over CAN hardware via interface
    if (CanIf_Transmit(pduId, PduInfoPtr) == E_OK) {
        // printf("PduR: Successfully transmitted PDU ID %d with length %d\n", pduId, pduLength);
        return E_OK;
    } else {
        Det_ReportError(1, 0, 2, PDUR_E_TRANSMIT_FAILED);  // Report error if transmission fails
        return E_NOT_OK;
    }
}


/******************************************************************************
- Name       : PduR_UserLoTpTxConfirmation
- Param      : id     : ID of the transmitted PDU
-              result : PDU transmission result (E_OK or E_NOT_OK)
- Return     : None
- Contents   : Confirms PDU transmission result
- Author     : 
- Note       : Called to confirm the result of a PDU transmission.
 ******************************************************************************/
FUNC(void, PDUR_CODE)
PduR_UserLoTpTxConfirmation(PduIdType id, Std_ReturnType result) {
    // printf("PduR: Tx confirmation for PDU ID %d, Result: %d\n", id, result);
}

/******************************************************************************
- Name       : PduR_UserLoTpRxIndication
- Param      : id      : ID of the received PDU
-              result  : PDU reception result (E_OK or E_NOT_OK)
- Return     : None
- Contents   : Handles received signal and reports result
- Author     : 
- Note       : Called when a PDU is received; result indicates reception status.
 ******************************************************************************/
FUNC(void, PDUR_CODE)
PduR_UserLoTpRxIndication(PduIdType id, Std_ReturnType result) {
    if (result == E_OK) {
        // printf("PduR: Successfully received PDU ID %d\n", id);
    } else {
        Det_ReportError(1, 0, 3, PDUR_E_PARAM_POINTER);  // Report error if reception failed
        // printf("PduR: Failed to receive PDU ID %d\n", id);
    }
}