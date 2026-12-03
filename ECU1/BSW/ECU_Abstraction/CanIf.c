#include "CanIf.h"
#include "Det.h"
#include <stdio.h>


volatile uint8 TrackedSdu;
// Volatile global variables to track individual signals
volatile uint8 TrackedWiperSpeed;    // Tracks WiperSpeed (8-bit)
volatile uint8 TrackedWarningStatus; // Tracks warningStatus (8-bit)


// Global variables storing CAN Interface state and configuration
STATIC VAR( CanIf_ConfigType, CANIF_VAR) CanIf_Config;
STATIC VAR(uint8, COM_VAR) CanIf_State = 0;  // Initialization state (0: Uninitialized, 1: Initialized)

/******************************************************************************
- Name       : CanIf_Init
- Param      : config : Configuration for CanIf (CanIf_ConfigType)
- Return     : None
- Contents   : Initializes CanIf with the provided configuration
- Author     : 
- Note       : Stores configuration info and updates CanIf state
 ******************************************************************************/
FUNC(void, CANIF_CODE)
CanIf_Init(P2CONST(CanIf_ConfigType, AUTOMATIC, RTE_APPL_DATA) configPtr) {
    // Check if the configuration pointer is valid
    if (configPtr == NULL_PTR) {
        Det_ReportError(1, 0, 0, CANIF_E_PARAM_POINTER);  // Report error if pointer is NULL
        return;
    }

    // Save configuration to global variable and update CAN Interface state
    CanIf_Config = *configPtr;
    CanIf_State = 1;  // Mark as initialized
    // printf("CanIf: Initialized with config - Channel: %d, MaxPduCount: %d\n", 
    //        CanIf_Config.comChannel, CanIf_Config.MaxPduCount);
}

/******************************************************************************
- Name       : CanIf_Transmit
- Param      : TxPduId    - ID of the PDU to transmit
-              PduInfoPtr - Pointer to PDU data to transmit
- Return     : E_OK if transmission succeeds, E_NOT_OK on error
- Contents   : Transmits PDU data via CanIf
- Author     : 
- Note       : Sends CAN data through the PDU Interface
 ******************************************************************************/
FUNC(Std_ReturnType, CANIF_CODE)
CanIf_Transmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, RTE_APPL_DATA) PduInfoPtr) {
    // Check if PDU data pointer is valid
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(1, 0, 1, CANIF_E_PARAM_POINTER);  // Report error if pointer is NULL
        return E_NOT_OK;
    }

    // Access raw data from PduInfoPtr->SduDataPtr (uint8* type)
    const uint8* dataPtr = PduInfoPtr->SduDataPtr;
		
		
		// Assign values to tracked volatile variables (big-endian: high byte first, low byte second)
    TrackedWiperSpeed = dataPtr[0];
    TrackedWarningStatus = dataPtr[1];                


    // Call Can_Write to transmit CAN data through hardware
    // Assume Hth is the hardware transmit handle (from PduInfoPtr or predefined)
    Can_HwHandleType Hth = 5;  // Assumed Hth from a valid source
    Can_IdType CanID = 07;
    Can_PduType CanPdu;

    // Convert PduInfoPtr to Can_PduType for Can_Write
    CanPdu.swPduHandle = TxPduId;  // Assumed ID from PDU data
    CanPdu.length = PduInfoPtr->SduLength;  // Length
    CanPdu.sdu = PduInfoPtr->SduDataPtr;  // PDU data
    CanPdu.id = CanID; //
		
		TrackedSdu = *(PduInfoPtr->SduDataPtr);
	
		
    // Call Can_Write to transmit the CAN message
    if (Can_Write(Hth, &CanPdu) != E_OK) {
        Det_ReportError(1, 0, 2, CANIF_E_SEND_FAILED);  // Report error if transmission fails
        return E_NOT_OK;
    }

    // Return success if transmitted successfully
    return E_OK;
}
/******************************************************************************
- Name       : CanIf_DeInit
- Param      : None
- Return     : None
- Contents   : Releases CanIf resources
- Author     : 
- Note       : Called to shut down and release CanIf resources when no longer needed
 ******************************************************************************/
FUNC(void, CANIF_CODE)
CanIf_DeInit(void) {
    // Check if CanIf is initialized
    if (CanIf_State == 0) {
        Det_ReportError(1, 0, 2, CANIF_E_NOT_INITIALIZED);  // Report error if not initialized
        return;
    }

    // Release resources if needed
    CanIf_State = 0;  // Mark CanIf as deinitialized
    // printf("CanIf: Released resources and stopped CAN Interface\n");
}