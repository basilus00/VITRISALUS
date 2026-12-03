#ifndef WDG_H_
#define WDG_H_

#include "Std_Types.h"
#include "Compiler.h"
#include <stdio.h>

/* Timeout supervision thresholds (ticks) mapped to STM32F407VGT6 IWDG reload windows */
#define WDG_TIMEOUT_FAST  50U
#define WDG_TIMEOUT_SLOW  200U

// Watchdog operating modes
typedef enum {
    WDGIF_OFF_MODE,
    WDGIF_SLOW_MODE,
    WDGIF_FAST_MODE
} WdgIf_ModeType;

void Wdg_Init(void);

void Wdg_Trigger(void);

void Wdg_SetMode(WdgIf_ModeType Mode);

void Wdg_CheckTimeout(void);

#endif /* WDG_H_ */