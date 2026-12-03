#ifndef NVBLOCK_H
#define NVBLOCK_H

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

/*----------------------------------------------------------------------------*/
/* API Declarations                                                           */
/*----------------------------------------------------------------------------*/

/* API to write error data to NVM */
FUNC(void, RTE_CODE) HandleErrorToNVM(void);


#endif /* NVBLOCK_H */