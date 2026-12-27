#ifndef CANIF_H
#define CANIF_H

#include "Std_Types.h"
#include "Compiler.h"  
#include "Det.h"
#include "PDU_R.h"
#include "Can.h"


/* CAN Interface configuration type definition */
typedef struct {
    uint8 comChannel;     // Communication channel (e.g., CAN Channel)
    uint16 MaxPduCount;   // Maximum number of PDUs that can be transmitted
} CanIf_ConfigType;

/* Function declarations */

/*************************************************************************************
- Name       : CanIf_Init
- Param      : config - Pointer to CAN Interface configuration
- Return     : None
- Contents   : Initializes CAN Interface with the given configuration
- Author     : 
- Note       : Validates configuration and initializes CAN Interface
 *************************************************************************************/
FUNC(void, CANIF_CODE)
CanIf_Init(P2CONST(CanIf_ConfigType, AUTOMATIC, RTE_APPL_DATA) config);

/*************************************************************************************
- Name       : CanIf_DeInit
- Param      : None
- Return     : None
- Contents   : Deinitializes CAN Interface
- Author     : 
- Note       : Deinitializes and releases CAN Interface resources.
 *************************************************************************************/
FUNC(void, CANIF_CODE)
CanIf_DeInit(void);

/*************************************************************************************
- Name       : CanIf_Transmit
- Param      : TxPduId     - ID of the PDU to transmit
-              PduInfoPtr  - Pointer to PDU data to transmit
- Return     : E_OK if transmission succeeds, E_NOT_OK on error
- Contents   : Transmits PDU data via CAN Interface
- Author     : 
- Note       : Sends PDU signals over CAN Interface.
 *************************************************************************************/
FUNC(Std_ReturnType, CANIF_CODE)
CanIf_Transmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, RTE_APPL_DATA) PduInfoPtr);

#endif /* CANIF_H */