#include "RainSensor.h"
#include "Rte_RainSensor.h"
#include <stdio.h>

/*----------------------------------------------------------------------------*/
/* Function Implementations                                                   */
/*----------------------------------------------------------------------------*/

/* Initialize rain sensor */
FUNC(void, AUTOMATIC) RainSensor_Init(void) {
    printf("RainSensor: Initialized.\n");
}

/******************************************************************************/  
/* Runnable: GetRainDensity                                                   */
/* Reads rain density value from BSW via RTE and writes it to RTE             */  
/******************************************************************************/  
FUNC(void, AUTOMATIC) GetRainDensity(void) {
    uint8 rainDensity = 0; // 0-100%

    /* Call RTE API to read sensor data from BSW */
    Std_ReturnType status = Rte_Call_RP_RainSensor_RainDensity(&rainDensity);
    /* Write data down to RTE */
    Rte_Write_PP_RainSensor_RainDensity(&rainDensity);
}