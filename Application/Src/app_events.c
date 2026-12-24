#include "app_events.h"
#include "rtos_objects.h"
#include "performance.h"

static SystemState_t currentState = SYSTEM_IDLE;
static AppLatencyStats_t latencyStats = {0};

void App_HandleEvent(AppEvent_t event)
{
    uint32_t latency = 0U;

    /* Measure time from ISR timestamp to task processing */
    if (event.event == EVENT_BUTTON_PRESSED)
    {
        uint32_t processedTime = Performance_GetCycles();

        latency = Performance_GetElapsedCycles(
            event.timestamp,
            processedTime
        );
    }

    if (osMutexAcquire(SystemMutexHandle, osWaitForever) != osOK)
        return;

    switch ((SystemEvent_t)event.event)
    {
        case EVENT_BUTTON_PRESSED:
            if (currentState == SYSTEM_IDLE)
                currentState = SYSTEM_RUNNING;
            else if (currentState == SYSTEM_RUNNING)
                currentState = SYSTEM_IDLE;
            else if (currentState == SYSTEM_FAULT)
                currentState = SYSTEM_IDLE;
            break;

        case EVENT_SYSTEM_START:
            currentState = SYSTEM_RUNNING;
            break;

        case EVENT_SYSTEM_WARNING:
            currentState = SYSTEM_WARNING;
            break;

        case EVENT_SYSTEM_FAULT:
            currentState = SYSTEM_FAULT;
            break;

        default:
            break;
    }

    /* Update latency statistics for button events */
    if (event.event == EVENT_BUTTON_PRESSED)
    {
        if (latencyStats.samples == 0U)
        {
            latencyStats.min_cycles = latency;
            latencyStats.max_cycles = latency;
        }
        else
        {
            if (latency < latencyStats.min_cycles)
                latencyStats.min_cycles = latency;

            if (latency > latencyStats.max_cycles)
                latencyStats.max_cycles = latency;
        }

        latencyStats.total_cycles += latency;
        latencyStats.samples++;
    }

    osMutexRelease(SystemMutexHandle);
}

SystemState_t App_GetSystemState(void)
{
    SystemState_t state;

    if (osMutexAcquire(SystemMutexHandle, osWaitForever) == osOK)
    {
        state = currentState;
        osMutexRelease(SystemMutexHandle);
    }
    else
    {
        state = SYSTEM_FAULT;
    }

    return state;
}

void App_GetLatencyStats(AppLatencyStats_t *stats)
{
    if (stats == NULL)
        return;

    if (osMutexAcquire(SystemMutexHandle, osWaitForever) == osOK)
    {
        *stats = latencyStats;
        osMutexRelease(SystemMutexHandle);
    }
}
