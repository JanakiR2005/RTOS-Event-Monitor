#ifndef APP_EVENTS_H
#define APP_EVENTS_H

#include <stdint.h>

typedef enum
{
    EVENT_NONE = 0,
    EVENT_BUTTON_PRESSED,
    EVENT_SYSTEM_START,
    EVENT_SYSTEM_WARNING,
    EVENT_SYSTEM_FAULT
} SystemEvent_t;

typedef enum
{
    SYSTEM_IDLE = 0,
    SYSTEM_RUNNING,
    SYSTEM_WARNING,
    SYSTEM_FAULT
} SystemState_t;

typedef struct
{
    uint32_t event;
    uint32_t timestamp;
} AppEvent_t;

typedef struct
{
    uint32_t samples;
    uint32_t min_cycles;
    uint32_t max_cycles;
    uint64_t total_cycles;
} AppLatencyStats_t;

void App_HandleEvent(AppEvent_t event);
SystemState_t App_GetSystemState(void);
void App_GetLatencyStats(AppLatencyStats_t *stats);

#endif
