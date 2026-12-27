#include "Rte_HumanInput.h"
#include "HumanInput.h"
#include <stdio.h>

/*----------------------------------------------------------------------------*/
/* Global variable storing user input data                                    */
/*----------------------------------------------------------------------------*/
WiperModeType HumanInput_WiperMode = WIPER_MODE_OFF;

/*----------------------------------------------------------------------------*/
/* Write user wiper mode data to RTE                                          */
/*----------------------------------------------------------------------------*/
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_HumanInput_ProvideWiperMode(VAR(WiperModeType, AUTOMATIC) inputMode)
{
    if (inputMode < WIPER_MODE_OFF || inputMode > WIPER_MODE_CLEAN) {
        return E_NOT_OK;  // Reject invalid mode values
    }

    HumanInput_WiperMode = inputMode;
    return E_OK;
}

/*----------------------------------------------------------------------------*/
/* Call main runnable to provide user input data to the system                */
/*----------------------------------------------------------------------------*/
FUNC(void, RTE_CODE)
Rte_Call_PP_HumanInput_TriggerInput(void)
{
    ProvideHumanInputData();  // Invoke runnable that writes data to RTE
}