
#ifndef PERFORMANCE_H
#define PERFORMANCE_H

#include "stm32f4xx.h"
#include <stdint.h>

void Performance_Init(void);
uint32_t Performance_GetCycles(void);
uint32_t Performance_GetElapsedCycles(uint32_t start,
                                      uint32_t end);

#endif
