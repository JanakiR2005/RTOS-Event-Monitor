
#ifndef LED_HAL_H
#define LED_HAL_H

#include "stm32f4xx_hal.h"

/* Onboard LED: PA5 */
#define LED_GPIO_PORT GPIOA
#define LED_GPIO_PIN  GPIO_PIN_5

void LED_Init(void);
void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);

#endif /* LED_HAL_H */
