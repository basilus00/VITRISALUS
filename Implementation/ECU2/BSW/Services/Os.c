#include "Os.h"
#include "Rte_RainWiperActuator.h"
#include "RainWiperActuator.h"  
#include "stm32f4xx.h"
#include <stdio.h>

int ReadControlSignal_Task_Toggle = 0;  // 0 = OFF, 1 = ON
int Actuator_Task_Toggle = 0;           // 0 = OFF, 1 = ON
static int a = 1;                       // Placeholder variable
static Rte_ControlDataType controlData; // Shared global control data structure

// STM32F407VGT6 channel IDs mapped to PWM timer output and GPIO warning indicator
#define WIPER_CHANNEL_ID           0U  // PWM channel for wiper motor (e.g., STM32F407VGT6 TIMx_CHy)
#define WARNING_LIGHT_CHANNEL_ID   1U  // DIO channel for warning indicator (e.g., STM32F407VGT6 GPIO pin)

DeclareTask(ReadControlSignal_Task);
DeclareTask(Actuator_Task);

void SystemInit(void) {
    /* STM32F407VGT6 CMSIS SystemInit() configures clock tree (up to 168 MHz) and FPU;
       add board-specific peripheral/clock initialization here if needed */
} 

int main(void) {
    SystemCoreClockUpdate();
    StartOS();
    while (1); /* Infinite loop; OS scheduler takes over */
    return 0;
}

TASK(ReadControlSignal_Task) {
    while (TRUE) {
        WaitEvent(EVT_CONTROL_SIGNAL_READ);
        ReadControlSignal_Task_Toggle = 1;
        if (Rte_Run_Swc_ReadControlSignal(&controlData) == SWC_OK) {  // Read control signal via SWC into controlData
            ReadControlSignal_Task_Toggle = 0;
            SetEvent(Actuator_Task, EVT_CONTROL_SIGNAL_UPDATE);
            ClearEvent(EVT_CONTROL_SIGNAL_READ);
            ChainTask(Actuator_Task);
        } else {
            ReadControlSignal_Task_Toggle = 0;
            ClearEvent(EVT_CONTROL_SIGNAL_READ);
        }
    }
}

TASK(Actuator_Task) {
    while (TRUE) {
        WaitEvent(EVT_CONTROL_SIGNAL_UPDATE);
        Actuator_Task_Toggle = 1;

        // Read updated control data from RTE into controlData
        if (Rte_ReadDataControlSignal(&controlData) == RTE_OK) {
            uint8_t wiperDutyCycle = (uint8_t)controlData.wiperSpeed;
            Rte_Run_Swc_ChangeSpeedWiper(WIPER_CHANNEL_ID, wiperDutyCycle);  // Pass PWM channelId for wiper motor

            Dio_LevelType lightLevel = (controlData.warningLight == 1) ? DIO_HIGH : DIO_LOW;
            Rte_Run_Swc_ChangeWarningLight(WARNING_LIGHT_CHANNEL_ID, lightLevel);  // Pass DIO channelId for warning light
        }

        Actuator_Task_Toggle = 0;
        ClearEvent(EVT_CONTROL_SIGNAL_UPDATE);
    }
}