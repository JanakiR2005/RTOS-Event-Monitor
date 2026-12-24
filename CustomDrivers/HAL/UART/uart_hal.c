
#include "uart_hal.h"
#include "usart.h"

void UART_Init(void)
{
    /*
     * USART2 is initialised by CubeMX through MX_USART2_UART_Init().
     * No reinitialisation is required here.
     */
}

HAL_StatusTypeDef UART_Transmit(const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout)
{
    return HAL_UART_Transmit(&DEBUG_UART_HANDLE,
                             (uint8_t *)data,
                             size,
                             timeout);
}

HAL_StatusTypeDef UART_Receive(uint8_t *data,
                               uint16_t size,
                               uint32_t timeout)
{
    return HAL_UART_Receive(&DEBUG_UART_HANDLE,
                            data,
                            size,
                            timeout);
}
