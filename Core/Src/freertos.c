/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app_events.h"
#include "rtos_objects.h"
#include "led_hal.h"
#include "uart_hal.h"
#include <string.h>
#include "performance.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
volatile uint32_t cpuStressExecutionCycles = 0U;
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for MonitorTask */
osThreadId_t MonitorTaskHandle;
const osThreadAttr_t MonitorTask_attributes = {
  .name = "MonitorTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for EventTask */
osThreadId_t EventTaskHandle;
const osThreadAttr_t EventTask_attributes = {
  .name = "EventTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for ControlTask */
osThreadId_t ControlTaskHandle;
const osThreadAttr_t ControlTask_attributes = {
  .name = "ControlTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for CommTask */
osThreadId_t CommTaskHandle;
const osThreadAttr_t CommTask_attributes = {
  .name = "CommTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for CPUStressTask */
osThreadId_t CPUStressTaskHandle;
const osThreadAttr_t CPUStressTask_attributes = {
  .name = "CPUStressTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for EventQueue */
osMessageQueueId_t EventQueueHandle;
const osMessageQueueAttr_t EventQueue_attributes = {
  .name = "EventQueue"
};
/* Definitions for SystemMutex */
osMutexId_t SystemMutexHandle;
const osMutexAttr_t SystemMutex_attributes = {
  .name = "SystemMutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartMonitorTask(void *argument);
void StartEventTask(void *argument);
void StartControlTask(void *argument);
void StartCommTask(void *argument);
void StartCPUStressTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of SystemMutex */
  SystemMutexHandle = osMutexNew(&SystemMutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of EventQueue */
  EventQueueHandle = osMessageQueueNew(
      10, sizeof(AppEvent_t), &EventQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of MonitorTask */
  MonitorTaskHandle = osThreadNew(StartMonitorTask, NULL, &MonitorTask_attributes);

  /* creation of EventTask */
  EventTaskHandle = osThreadNew(StartEventTask, NULL, &EventTask_attributes);

  /* creation of ControlTask */
  ControlTaskHandle = osThreadNew(StartControlTask, NULL, &ControlTask_attributes);

  /* creation of CommTask */
  CommTaskHandle = osThreadNew(StartCommTask, NULL, &CommTask_attributes);

  /* creation of CPUStressTask */
  //CPUStressTaskHandle = osThreadNew(StartCPUStressTask, NULL, &CPUStressTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartMonitorTask */
/**
* @brief Function implementing the MonitorTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartMonitorTask */
void StartMonitorTask(void *argument)
{
  /* USER CODE BEGIN StartMonitorTask */
    uint32_t monitorCounter = 0;

    for (;;)
    {
        monitorCounter++;

        if (monitorCounter == 20)
        {
            AppEvent_t event = {
                .event = EVENT_SYSTEM_WARNING,
                .timestamp = Performance_GetCycles()
            };

            osMessageQueuePut(EventQueueHandle, &event, 0U, 0U);
        }

        if (monitorCounter == 40)
        {
            AppEvent_t event = {
                .event = EVENT_SYSTEM_FAULT,
                .timestamp = Performance_GetCycles()
            };

            osMessageQueuePut(EventQueueHandle, &event, 0U, 0U);
        }

        osDelay(500);
    }
  /* USER CODE END StartMonitorTask */
}

/* USER CODE BEGIN Header_StartEventTask */
/**
* @brief Function implementing the EventTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartEventTask */
void StartEventTask(void *argument)
{
  /* USER CODE BEGIN StartEventTask */
	AppEvent_t receivedEvent;

	for (;;)
	{
		if (osMessageQueueGet(EventQueueHandle,
	                          &receivedEvent,
	                          NULL,
	                          osWaitForever) == osOK)
	    {
			App_HandleEvent(receivedEvent);
	    }
	}

  /* USER CODE END StartEventTask */
}

/* USER CODE BEGIN Header_StartControlTask */
/**
* @brief Function implementing the ControlTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartControlTask */
void StartControlTask(void *argument)
{
  /* USER CODE BEGIN StartControlTask */
	SystemState_t currentState;

	for (;;)
	{
	    currentState = App_GetSystemState();

	    switch (currentState)
	    {
	        case SYSTEM_IDLE:
	            LED_Off();
	            break;

	        case SYSTEM_RUNNING:
	            LED_On();
	            break;

	        case SYSTEM_WARNING:
	            LED_Toggle();
	            break;

	        case SYSTEM_FAULT:
	            LED_Off();
	            break;

	        default:
	            LED_Off();
	            break;
	    }

	    osDelay(100);
	}

  /* USER CODE END StartControlTask */
}

/* USER CODE BEGIN Header_StartCommTask */
/**
* @brief Function implementing the CommTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartCommTask */
void StartCommTask(void *argument)
{
  /* USER CODE BEGIN StartCommTask */
	char runtimeStats[512];

    SystemState_t currentState;
    AppLatencyStats_t stats;

    char message[220];
    const char *stateName;

    uint32_t averageCycles;
    uint32_t minUs, avgUs, maxUs;
    uint32_t stressCycles, stressUs;

    for (;;)
    {
    	vTaskGetRunTimeStats(runtimeStats);
    	UART_Transmit(
    	    (const uint8_t *)runtimeStats,
    	    strlen(runtimeStats),
    	    500
    	);
    	currentState = App_GetSystemState();
        App_GetLatencyStats(&stats);

        switch (currentState)
        {
            case SYSTEM_IDLE:    stateName = "IDLE"; break;
            case SYSTEM_RUNNING: stateName = "RUNNING"; break;
            case SYSTEM_WARNING: stateName = "WARNING"; break;
            case SYSTEM_FAULT:   stateName = "FAULT"; break;
            default:             stateName = "UNKNOWN"; break;
        }

        stressCycles = cpuStressExecutionCycles;

        stressUs = (uint32_t)(
            ((uint64_t)stressCycles * 1000000ULL) / SystemCoreClock
        );

        if (stats.samples > 0U)
        {
            averageCycles = (uint32_t)(
                stats.total_cycles / stats.samples
            );

            minUs = (uint32_t)(
                ((uint64_t)stats.min_cycles * 1000000ULL)
                / SystemCoreClock
            );

            avgUs = (uint32_t)(
                ((uint64_t)averageCycles * 1000000ULL)
                / SystemCoreClock
            );

            maxUs = (uint32_t)(
                ((uint64_t)stats.max_cycles * 1000000ULL)
                / SystemCoreClock
            );

            snprintf(message, sizeof(message),
                "State: %s | Latency us: Min=%lu Avg=%lu Max=%lu "
                "| Stress elapsed: %lu us (%lu cycles) | Samples=%lu\r\n",
                stateName,
                (unsigned long)minUs,
                (unsigned long)avgUs,
                (unsigned long)maxUs,
                (unsigned long)stressUs,
                (unsigned long)stressCycles,
                (unsigned long)stats.samples);
        }
        else
        {
            snprintf(message, sizeof(message),
                "State: %s | Stress elapsed: %lu us (%lu cycles) "
                "| Waiting for button events...\r\n",
                stateName,
                (unsigned long)stressUs,
                (unsigned long)stressCycles);
        }

        UART_Transmit(
            (const uint8_t *)message,
            strlen(message),
            100
        );

        osDelay(1000);
    }
  /* USER CODE END StartCommTask */
}

/* USER CODE BEGIN Header_StartCPUStressTask */
/**
* @brief Function implementing the CPUStressTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartCPUStressTask */
void StartCPUStressTask(void *argument)
{
  /* USER CODE BEGIN StartCPUStressTask */
    volatile uint32_t counter = 0U;

    uint32_t startCycles;
    uint32_t endCycles;

    for (;;)
    {
        startCycles = Performance_GetCycles();

        for (uint32_t i = 0U; i < 10000U; i++)
        {
            counter++;
        }

        endCycles = Performance_GetCycles();

        cpuStressExecutionCycles =
            Performance_GetElapsedCycles(startCycles, endCycles);
    }
  /* USER CODE END StartCPUStressTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

