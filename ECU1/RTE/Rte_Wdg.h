#ifndef RTE_WDG_H
#define RTE_WDG_H

#include "WdgM.h"

#include "Std_Types.h"
#include "Compiler.h"
#include "Compiler_Cfg.h"

extern FUNC(WdgM_StatusType, RTE_CODE) Rte_Call_WdgM_TriggerWatchdog(void);

extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_WdgM_SetMode(WdgIf_ModeType Mode);

#endif /* RTE_WDG_H_ */