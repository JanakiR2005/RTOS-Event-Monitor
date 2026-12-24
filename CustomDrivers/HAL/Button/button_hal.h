
#ifndef BUTTON_HAL_H
#define BUTTON_HAL_H

#include "stm32f4xx_hal.h"

#define BUTTON_GPIO_PORT GPIOC
#define BUTTON_GPIO_PIN  GPIO_PIN_13

void BUTTON_Init(void);
GPIO_PinState BUTTON_Read(void);

#endif /* BUTTON_HAL_H */
