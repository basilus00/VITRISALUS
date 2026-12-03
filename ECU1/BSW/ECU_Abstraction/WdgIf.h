#ifndef WDGIF_H_
#define WDGIF_H_

#include "Std_Types.h"
#include "Wdg.h"

/* Watchdog modes mapped to STM32F407VGT6 IWDG/WWDG prescaler configurations */
typedef enum {
    WDGIF_MODE_OFF = 0U,
    WDGIF_MODE_SLOW,
    WDGIF_MODE_FAST
} WdgIf_ModeType;

void WdgIf_Init(void);
void WdgIf_Trigger(void);
void WdgIf_SetMode(WdgIf_ModeType Mode);
void WdgIf_CheckTimeout(void);

#endif /* WDGIF_H_ */