
#ifndef BUTTON_REG_H
#define BUTTON_REG_H

#include "stm32f4xx.h"

#define BUTTON_REG_PIN 13U

void BUTTON_REG_Init(void);
uint8_t BUTTON_REG_Read(void);

#endif /* BUTTON_REG_H */
