#ifndef NVM_H
#define NVM_H

#include "Compiler.h"   
#include "Std_Types.h"   

#define NVM_E_PARAM_BLOCK_ID 0x01  /* Example error code for invalid block ID */


/* DTC definitions in hex */
#define B1C10 0x1C10  /* Rain Sensor Signal Out of Range */
#define B1C11 0x1C11  /* Rain Sensor No Response */
#define U1010 0x1010  /* Lost Communication with Rain Sensor via CAN */
#define U1011 0x1011  /* Lost Communication with Wiper Motor Control ECU via CAN */
#define C1E10 0x1E10  /* Wiper Control ECU Memory Failure */

#define MAX_ERRORS 5
typedef uint16 Nvm_BockIdType;
typedef uint16 Nvm_DataBuffer_Type;

typedef struct {
    Nvm_BockIdType BlockId;
    Nvm_DataBuffer_Type DataBuffer;
} Nvm_Error_Type;

FUNC(Std_ReturnType, NVM_CODE) NvM_ReadBlock(VAR(uint16 , NvM_BlockIdType) BlockId, 
                                P2VAR(void, AUTOMATIC, NVM_APPL_DATA) DataBuffer);
FUNC(Std_ReturnType, NVM_CODE) NvM_WriteBlock(VAR(uint16 , NvM_BlockIdType) BlockId, 
                                CONSTP2VAR(void, AUTOMATIC, NVM_APPL_DATA) DataBuffer);

#endif /* NVM_H */