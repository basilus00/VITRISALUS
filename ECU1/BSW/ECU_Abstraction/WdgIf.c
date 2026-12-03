#include "WdgIf.h"

/* Software state tracking for STM32F407VGT6 watchdog (IWDG/WWDG) */
static uint32 WdgIf_ReloadCounter = 0U;
static boolean WdgIf_TimeoutFlag = FALSE;

void WdgIf_Init(void)
{
    WdgIf_ReloadCounter = 0U;
    WdgIf_TimeoutFlag = FALSE;
    /* Initializes STM32F407VGT6 IWDG/WWDG via MCAL Wdg driver */
    Wdg_Init();
}

void WdgIf_Trigger(void)
{
    /* Refreshes IWDG key register (KR = 0xAAAA) / WWDG counter via Wdg_Trigger */
    Wdg_Trigger();
    WdgIf_ReloadCounter++;
    WdgIf_TimeoutFlag = FALSE;
}

void WdgIf_SetMode(WdgIf_ModeType Mode)
{
    /* Maps watchdog mode (e.g., OFF/SLOW/FAST) to STM32F407VGT6 prescaler/reload */
    Wdg_SetMode(Mode);
}

void WdgIf_CheckTimeout(void)
{
    /* STM32F407VGT6 IWDG triggers a hardware reset on expiry rather than a status flag;
       check software supervision / Wdg driver status */
    Wdg_CheckTimeout();
}