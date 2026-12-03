#include "Rte_NVBlock.h"
#include <stdio.h>

/*----------------------------------------------------------------------------*/
/* Global variable storing NVM error data                                     */
/*----------------------------------------------------------------------------*/
uint16 StoredErrorCode = 0; 

/******************************************************************************/  
/* API: Rte_Read_PP_NVBlock_GetErrorData                                      */
/* Read error data from RTE                                                   */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Read_PP_NVBlock_GetErrorData(P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) errorData) {
    if (errorData == NULL_PTR) {
        return E_NOT_OK;
    }
    *errorData = StoredErrorCode;
    return E_OK;
}

/******************************************************************************/  
/* API: Rte_Call_NVManager_StoreError                                         */
/* Call NVM Manager to store error data                                       */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Call_NVManager_StoreError(P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) errorData) {
    if (errorData == NULL_PTR) {
        return E_NOT_OK;
    }

    // Call NVM Manager to write into non-volatile memory
    NvM_WriteBlock(NVM_E_PARAM_BLOCK_ID, errorData);
    
    return E_OK;
}

FUNC(void, RTE_CODE) Rte_Call_PP_HandleErrorToNVM(void){
    HandleErrorToNVM();
}