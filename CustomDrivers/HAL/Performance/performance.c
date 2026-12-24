
#include "performance.h"

void Performance_Init(void)
{
    /* Enable access to the DWT and CoreDebug blocks */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    /* Reset the cycle counter */
    DWT->CYCCNT = 0U;

    /* Enable the cycle counter */
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t Performance_GetCycles(void)
{
    return DWT->CYCCNT;
}

uint32_t Performance_GetElapsedCycles(uint32_t start,
                                      uint32_t end)
{
    /* Unsigned subtraction handles counter wraparound */
    return (uint32_t)(end - start);
}
