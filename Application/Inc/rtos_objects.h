#ifndef RTOS_OBJECTS_H
#define RTOS_OBJECTS_H

#include "cmsis_os.h"

/* RTOS objects defined in freertos.c */
extern osMessageQueueId_t EventQueueHandle;
extern osMutexId_t SystemMutexHandle;

#endif
