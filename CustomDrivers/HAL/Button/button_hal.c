
#include "button_hal.h"

/*
 * PC13 is configured by CubeMX as GPIO_EXTI13.
 * Do not reconfigure it here.
 */

void BUTTON_Init(void)
{
    /* GPIO and EXTI are initialized by MX_GPIO_Init(). */
}

GPIO_PinState BUTTON_Read(void)
{
    return HAL_GPIO_ReadPin(BUTTON_GPIO_PORT,
                            BUTTON_GPIO_PIN);
}
