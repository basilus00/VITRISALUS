/* Include headers                                                            */  
/*----------------------------------------------------------------------------*/  
#include "Rte_RainSensor.h"
#include <stdio.h>

#define RTE_START_SEC_VAR
/*----------------------------------------------------------------------------*/
/* Global variable storing rain density data                                  */
/*----------------------------------------------------------------------------*/
uint8 RainDensity = 0;  /* Rain density */

#define RTE_STOP_SEC_VAR

#define RTE_START_SEC_CODE
/******************************************************************************/  
/* API: Rte_Call_RP_RainSensor_RainDensity                                    */
/* Read rain density value from IoHwAb                                        */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Call_RP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity) {
    if (rainDensity == NULL_PTR) {
        return E_NOT_OK;
    }

    /* Call IoHwAb API to read sensor data */
    Std_ReturnType status = IoHwAb_RainSensor_Read(rainDensity);

    return status;
}



/******************************************************************************/  
/* API: Rte_Write_PP_RainSensor_RainDensity                                   */
/* Write rain density value to other SWCs                                     */  
/******************************************************************************/  
FUNC(Std_ReturnType, RTE_CODE)  
Rte_Write_PP_RainSensor_RainDensity(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) rainDensity) {
    if (rainDensity == NULL_PTR) {
        return E_NOT_OK;
    }

    /* Update global rain density value */
    RainDensity = *rainDensity;

    return E_OK;
}


/*----------------------------------------------------------------------------*/  
/* Runnable API Implementations (Called by Application)                       */  
/*----------------------------------------------------------------------------*/  

FUNC(void, RTE_CODE) Rte_Call_PP_GetRainDensity(void) {
    GetRainDensity();
}

#define RTE_STOP_SEC_CODE
/* End of Rte_RainSensor.c */