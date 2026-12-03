#include "Rte_HumanInput.h"
#include "HumanInput.h"
#include <stdio.h>

/******************************************************************************/
/* Runnable: ProvideHumanInputData                                            */
/* Simulates the user selecting a wiper mode and passing it into the RTE      */
/******************************************************************************/
FUNC(void, AUTOMATIC) ProvideHumanInputData(void) {
    /* Simulate user input selecting wiper mode */
    WiperModeType selectedMode = WIPER_MODE_AUTO;  // Example: user selects Auto

    /* Write down to RTE through port interface */
    Std_ReturnType status = Rte_Write_PP_HumanInput_ProvideWiperMode(selectedMode);

    if (status == E_OK) {
        //printf("HumanInput: Wiper mode '%d' successfully written to RTE.\n", selectedMode);
    } else {
        //printf("HumanInput: Failed to write wiper mode to RTE.\n");
    }
}