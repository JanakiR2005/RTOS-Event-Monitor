
#include "led_hal.h"

/*
 * GPIO is configured by CubeMX in MX_GPIO_Init().
 * This function establishes the initial LED state.
 */
void LED_Init(void)
{
    HAL_GPIO_WritePin(LED_GPIO_PORT,
                      LED_GPIO_PIN,
                      GPIO_PIN_RESET);
}

void LED_On(void)
{
    HAL_GPIO_WritePin(LED_GPIO_PORT,
                      LED_GPIO_PIN,
                      GPIO_PIN_SET);
}

void LED_Off(void)
{
    HAL_GPIO_WritePin(LED_GPIO_PORT,
                      LED_GPIO_PIN,
                      GPIO_PIN_RESET);
}

void LED_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_GPIO_PORT, LED_GPIO_PIN);
}
