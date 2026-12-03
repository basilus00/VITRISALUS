#ifndef PDU_R_H
#define PDU_R_H

#include "Std_Types.h"
#include "Det.h"
#include "Compiler.h"  

/* AUTOSAR 4.2 data type definitions */
typedef uint16 PduIdType;
typedef uint16 PduR_PBConfigIdType;  // Configuration ID type for PDU Router
typedef uint16 PduR_RoutingPathGroupIdType;
typedef uint16 PduLengthType;

/* PDU Info structure containing PDU data and length */
typedef struct {
    uint8* SduDataPtr;        // Pointer to PDU data
    PduLengthType SduLength;  // PDU data length
} PduInfoType;

/* PDU Router state */
typedef enum {
    PDUR_UNINIT,  // Uninitialized
    PDUR_INIT     // Initialized
} PduR_StateType;

/* PDU Router configuration */
typedef struct {
    uint8 MaxPduRouterInstances;  // Maximum number of PDU Router instances
} PduR_ConfigType;

/* PDU Router PBConfig structure for post-build configuration */
typedef struct {
    uint16 MaxPduRouterInstances;  /* Maximum number of PDU Router instances */
    /* Add additional configuration fields if needed */
} PduR_PBConfigType;

/* API per section 8.3 */

/* Initialize PDU Router */
FUNC(void, PDUR_CODE) PduR_Init(P2CONST(PduR_PBConfigType, AUTOMATIC, RTE_APPL_DATA) ConfigPtr);

/* Get version information */
FUNC(void, PDUR_CODE) PduR_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, RTE_APPL_DATA) versioninfo);

/* Transmit PDU from upper layer to PDU Router */
FUNC(Std_ReturnType, PDUR_CODE) PduR_UserUpTransmit(PduIdType TxPduId, P2CONST(PduInfoType, AUTOMATIC, RTE_APPL_DATA) PduInfoPtr);

/* Transmit confirmation from PDU Router */
FUNC(void, PDUR_CODE) PduR_UserLoTpTxConfirmation(PduIdType id, Std_ReturnType result);

/* Receive indication from PDU Router */
FUNC(void, PDUR_CODE) PduR_UserLoTpRxIndication(PduIdType id, Std_ReturnType result);

#endif /* PDU_R_H */