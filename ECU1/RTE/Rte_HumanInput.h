#ifndef RTE_HUMANINPUT_H
#define RTE_HUMANINPUT_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

/*----------------------------------------------------------------------------*/
/* Global variable used to store user input data                              */
/*----------------------------------------------------------------------------*/
extern WiperModeType HumanInput_WiperMode;

/*----------------------------------------------------------------------------*/
/* RTE API to write user input data                                           */
/*----------------------------------------------------------------------------*/
FUNC(Std_ReturnType, RTE_CODE)
Rte_Write_PP_HumanInput_ProvideWiperMode(VAR(WiperModeType, AUTOMATIC) inputMode);

FUNC(void, RTE_CODE)
Rte_Call_PP_HumanInput_TriggerInput(void);  // Call main runnable to supply input data

#endif /* RTE_HUMANINPUT_H */