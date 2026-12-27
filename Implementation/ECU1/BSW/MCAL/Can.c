#include "Can.h"  // Standard CAN driver header

STATIC VAR (Can_StateType, CANDRV_VAR) Can_State = CAN_STATE_UNINITIALIZED;  // CAN driver state

/*************************************************************************************
- Name       : Can_Init
- Param      : Config - CAN hardware configuration for STM32F407VGT6 bxCAN (CAN1/CAN2).
- Return     : None
- Contents   : Initializes the CAN controller using the provided configuration.
- Author     : 
- Note       : Configures bit timing (prescaler, BS1, BS2, SJW), filter bank, and
-              mode on STM32F407VGT6 bxCAN before entering normal mode.
 *************************************************************************************/

FUNC(void, CAN_DRIVER_CODE)  
Can_Init(P2CONST(Can_ConfigType, AUTOMATIC, RTE_APPL_DATA) Config) {
    // Check if CAN configuration pointer is valid
    if (Config == NULL_PTR) {
        Det_ReportError(1, 0, 0, CAN_E_PARAM_CONFIG);  // Report error if config is NULL
        return;
    }

    // Initialize STM32F407VGT6 bxCAN (CAN1/CAN2) clock, GPIO pins, bit timing, and filters here
    Can_State = CAN_STATE_INITIALIZED;  // Mark CAN driver as initialized
    // printf("STM32F407VGT6 CAN Initialized.\n");
}
/*************************************************************************************
- Name       : Can_Write
- Param      : Hth       - Hardware transmit handle (mapped to STM32F407VGT6 Tx mailbox).
-              PduInfo   - PDU (Protocol Data Unit) information to transmit.
- Return     : E_OK if transmission is queued/succeeds, E_NOT_OK on error.
- Contents   : Writes PDU payload and identifier to an STM32F407VGT6 bxCAN Tx mailbox.
- Author     : 
- Note       : Supports up to 8 data bytes per standard CAN 2.0A/2.0B frame on STM32F407VGT6.
 *************************************************************************************/

FUNC(Std_ReturnType, CAN_DRIVER_CODE) 
Can_Write(Can_HwHandleType Hth, P2CONST(Can_PduType, AUTOMATIC, RTE_APPL_DATA) PduInfo) {
    (void)Hth;

    // Check if CAN driver is initialized
    if (Can_State != CAN_STATE_INITIALIZED) {
        Det_ReportError(1, 0, 2, CAN_E_NOT_INITIALIZED);
        return E_NOT_OK;
    }

    // Check if PDU data pointer is valid
    if (PduInfo == NULL_PTR || PduInfo->sdu == NULL_PTR || PduInfo->length > 8U) {
        Det_ReportError(1, 0, 2, CAN_E_PARAM_POINTER);  // Report error if PduInfo is invalid
        return E_NOT_OK;
    }

    // Load PduInfo->id (11-bit StdId / 29-bit ExtId), PduInfo->length (DLC), and PduInfo->sdu into bxCAN Tx mailbox
    return E_OK;
}
/*************************************************************************************
- Name       : Can_DeInit
- Param      : None
- Return     : None
- Contents   : Deinitializes the CAN controller and releases resources.
- Author     : 
- Note       : Places STM32F407VGT6 bxCAN back into initialization/sleep mode and disables clock.
 *************************************************************************************/

FUNC(void, CAN_DRIVER_CODE) 
Can_DeInit(void) {
    // Check if CAN driver is initialized
    if (Can_State != CAN_STATE_INITIALIZED) {
        Det_ReportError(1, 0, 0, CAN_E_NOT_INITIALIZED);  // Report error if CAN is not initialized
        return;
    }

    // Reset/stop STM32F407VGT6 bxCAN peripheral and release resources
    Can_State = CAN_STATE_UNINITIALIZED;  // Mark CAN driver as uninitialized
//     printf("CAN De-Initialized.\n");
}