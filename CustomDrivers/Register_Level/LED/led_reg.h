
#ifndef LED_REG_H
#define LED_REG_H

#include "stm32f4xx.h"

#define LED_REG_PIN  5U

void LED_REG_Init(void);
void LED_REG_On(void);
void LED_REG_Off(void);
void LED_REG_Toggle(void);

#endif /* LED_REG_H */
