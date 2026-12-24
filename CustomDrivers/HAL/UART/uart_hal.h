
#ifndef UART_HAL_H
#define UART_HAL_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define DEBUG_UART_HANDLE huart2

void UART_Init(void);

HAL_StatusTypeDef UART_Transmit(const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout);

HAL_StatusTypeDef UART_Receive(uint8_t *data,
                               uint16_t size,
                               uint32_t timeout);

#endif /* UART_HAL_H */
