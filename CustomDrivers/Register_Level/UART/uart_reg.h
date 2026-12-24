
#ifndef UART_REG_H
#define UART_REG_H

#include "stm32f4xx.h"
#include <stdint.h>

void UART_REG_Init(void);
void UART_REG_TransmitChar(uint8_t data);
void UART_REG_Transmit(const uint8_t *data, uint16_t length);
uint8_t UART_REG_ReceiveChar(void);

#endif /* UART_REG_H */
