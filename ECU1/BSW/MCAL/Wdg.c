#include "Wdg.h"

/* STM32F407VGT6 IWDG key register commands */
#define STM32F4_IWDG_KEY_RELOAD  0xAAAAU
#define STM32F4_IWDG_KEY_ENABLE  0xCCCCU

static uint32 watchdog_counter = 0U;
static uint32 watchdog_timeout = WDG_TIMEOUT_SLOW;
static WdgIf_ModeType Wdg_Mode = WDGIF_SLOW_MODE;

void Wdg_Init(void)
{
    watchdog_counter = 0U;
    Wdg_Mode = WDGIF_SLOW_MODE;
    watchdog_timeout = WDG_TIMEOUT_SLOW;
    /* Configure STM32F407VGT6 IWDG prescaler/reload and write STM32F4_IWDG_KEY_ENABLE to KR */
    //printf("STM32F407VGT6 IWDG Initialized (Timeout: %lu cycles)\n", (unsigned long)watchdog_timeout);
}

void Wdg_Trigger(void)
{
    /* Reload STM32F407VGT6 IWDG down-counter (IWDG->KR = STM32F4_IWDG_KEY_RELOAD) */
    watchdog_counter = 0U; // Reset software supervision counter
    //printf("Watchdog Triggered!\n");
}

void Wdg_SetMode(WdgIf_ModeType Mode)
{
    Wdg_Mode = Mode;

    if (Mode == WDGIF_SLOW_MODE)
    {
        watchdog_timeout = WDG_TIMEOUT_SLOW;
        /* Update IWDG prescaler/reload for longer timeout window */
        //printf("Watchdog set to SLOW mode\n");
    }
    else if (Mode == WDGIF_FAST_MODE)
    {
        watchdog_timeout = WDG_TIMEOUT_FAST;
        /* Update IWDG prescaler/reload for shorter timeout window */
        //printf("Watchdog set to FAST mode\n");
    }
    else
    {
        /* Note: STM32F407VGT6 IWDG cannot be disabled once started until MCU reset */
        //printf("Watchdog OFF Mode (No Reset)\n");
    }
}

void Wdg_CheckTimeout(void)
{
    watchdog_counter++;

    if (watchdog_counter > watchdog_timeout)
    {
        /* In hardware, an expired STM32F407VGT6 IWDG asserts an MCU reset */
        //printf("Watchdog Timeout! System Resetting...\n");
        watchdog_counter = 0U; // Reset simulated counter
    }
}