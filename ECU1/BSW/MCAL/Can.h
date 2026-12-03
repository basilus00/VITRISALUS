#ifndef CAN_H
#define CAN_H

#include "Det.h"
#include "PDU_R.h"
#include "Compiler.h"  
#include <stdint.h>

/*************************************************************************************
- STM32F407VGT6 bxCAN hardware configuration definition
 *************************************************************************************/
typedef struct {
    uint32_t bitrate;            // CAN bitrate (bps, e.g., 500000 for 500 kbps)
    uint32_t controller_id;      // CAN controller instance (0 = CAN1, 1 = CAN2 on STM32F407VGT6)
    const void* hardware_config; // Pointer to STM32F407VGT6 CAN timing / filter configuration
} Can_ConfigType;

/*************************************************************************************
- CAN hardware handle type (maps to logical Tx/Rx object / bxCAN mailbox)
 *************************************************************************************/
typedef uint16 Can_HwHandleType;  // Hardware object handle type

/*************************************************************************************
- CAN driver state
 *************************************************************************************/
typedef enum {
    CAN_STATE_UNINITIALIZED = 0,  // Uninitialized
    CAN_STATE_INITIALIZED         // Initialized
} Can_StateType;

/*************************************************************************************
- CAN PDU identifier type (11-bit standard or 29-bit extended ID)
 *************************************************************************************/
typedef uint32 Can_IdType;

/*************************************************************************************
- CAN PDU structure
 *************************************************************************************/
typedef struct {
    PduIdType swPduHandle;  // Software PDU handle
    uint8 length;           // PDU data length (0-8 bytes for bxCAN)
    Can_IdType id;          // CAN message ID (CanId)
    uint8* sdu;             // PDU payload pointer (SduData)
} Can_PduType;

/*************************************************************************************
- Initialize CAN driver
 *************************************************************************************/
FUNC(void, CAN_DRIVER_CODE)
Can_Init(P2CONST(Can_ConfigType, AUTOMATIC, RTE_APPL_DATA) ConfigPtr);

/*************************************************************************************
- Deinitialize CAN driver
 *************************************************************************************/
FUNC(void, CAN_DRIVER_CODE)
Can_DeInit(void);

/*************************************************************************************
- Transmit CAN PDU
 *************************************************************************************/
FUNC(Std_ReturnType, CAN_DRIVER_CODE)
Can_Write(Can_HwHandleType Hth, P2CONST(Can_PduType, AUTOMATIC, RTE_APPL_DATA) PduInfoPtr);

#endif /* CAN_H */