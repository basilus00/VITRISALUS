#include "os.h"
#include "Rte_RainWiperControl.h"
#include "Rte_RainSensor.h"
#include "stm32f4xx.h"
#include <stdio.h>

int  ReadRainSensor_Task_Toggle = 0; 
int  ReadUserInput_Task_Toggle = 0; 
int  WiperControl_Task_Toggle = 0; 
int  SendWiperData_Task_Toggle = 0;
WiperControlData data = {0, 0, 0};
volatile uint8_t Simulate_Error = 0;

/* STM32F407VGT6 system tick / timebase counter (incremented in SysTick_Handler / TIM ISR) */
static volatile uint32_t STM32_OsTickCounter = 0U;

uint32_t OsCnt_GetSystemCounter(void)
{
    return STM32_OsTickCounter;
}

DeclareTask(ReadRainSensor_Task);
DeclareTask(ReadUserInput_Task);
DeclareTask(WiperControl_Task);
DeclareTask(SendWiperData_Task);

void SystemInit(void)
{
    /* STM32F407VGT6 CMSIS SystemInit() configures PLL/SYSCLK (up to 168 MHz) and FPU;
       configure SysTick or hardware timer here if needed for OS timebase */
}

int main(void)
{
    /* Configure STM32F407VGT6 SysTick for 1 ms OS tick if SysTick is used */
    SystemCoreClockUpdate();
    StartOS();
    while (1) { /* Should not be executed */ }
    return 0;
}

/* Read Sensor Task */
TASK(ReadRainSensor_Task) {
	
	while (1) {
		WaitEvent(EVT_ReadRainDensity);
		ReadRainSensor_Task_Toggle = 1;			
		Rte_Call_PP_GetRainDensity();

    	SetEvent(WiperControl_Task, EVT_ProcessWiper); 
		/* Fault injection test hook */
		if (OsCnt_GetSystemCounter() == 2000U)
		{
			Simulate_Error = 1U;
		}
		if (Simulate_Error == 1U)
		{
			// printf("Sensor Task Failed! System will reset...\n");
			while (1);
		}

		ReadRainSensor_Task_Toggle = 0;
		ClearEvent(EVT_ReadRainDensity);
	}
}

/* Read User Input */
TASK(ReadUserInput_Task) {
	
	while (1) {
		WaitEvent(EVT_ReadUserInput);
		ReadUserInput_Task_Toggle = 1;			
		Rte_Call_PP_HumanInput_TriggerInput();

    	SetEvent(WiperControl_Task, EVT_ProcessWiper); 
		/* Fault injection test hook */
		if (OsCnt_GetSystemCounter() == 2000U)
		{
			Simulate_Error = 1U;
		}
		if (Simulate_Error == 1U)
		{
			// printf("Sensor Task Failed! System will reset...\n");
			while (1);
		}

		ReadUserInput_Task_Toggle = 0;
		ClearEvent(EVT_ReadUserInput);
	}
}

/* Process Data Task */
TASK(WiperControl_Task) {
    // EventMaskType eventMask;

	while (1) {
		WaitEvent(EVT_ProcessWiper);
		WiperControl_Task_Toggle = 1;
   
		Rte_Call_PP_CalcWiperSpeed(&data);
		Rte_Call_PP_HandleErrorToNVM();

    	SetEvent(SendWiperData_Task, EVT_DataReady); 
		WiperControl_Task_Toggle = 0;
		ClearEvent(EVT_ProcessWiper); 
	}
}

/* Send Data Task */
TASK(SendWiperData_Task) {
    // EventMaskType eventMask;
		
	while (1) {
		WaitEvent(EVT_DataReady);
		SendWiperData_Task_Toggle = 1;
			
    	Rte_Call_PP_SendControlSignal();	
		
		SendWiperData_Task_Toggle = 0;
		ClearEvent(EVT_DataReady);
		// SendData_Task_Toggle ^= 0x1U;
	}
}