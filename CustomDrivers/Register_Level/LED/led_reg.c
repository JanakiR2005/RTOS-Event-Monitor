
#include "led_reg.h"

void LED_REG_Init(void)
{
    /* Enable GPIOA peripheral clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* Configure PA5 as general-purpose output */
    GPIOA->MODER &= ~(3U << (LED_REG_PIN * 2U));
    GPIOA->MODER |=  (1U << (LED_REG_PIN * 2U));

    /* Push-pull output */
    GPIOA->OTYPER &= ~(1U << LED_REG_PIN);

    /* No pull-up or pull-down */
    GPIOA->PUPDR &= ~(3U << (LED_REG_PIN * 2U));

    /* Set initial state to LOW */
    GPIOA->BSRR = (1U << (LED_REG_PIN + 16U));
}

void LED_REG_On(void)
{
    GPIOA->BSRR = (1U << LED_REG_PIN);
}

void LED_REG_Off(void)
{
    GPIOA->BSRR = (1U << (LED_REG_PIN + 16U));
}

void LED_REG_Toggle(void)
{
    GPIOA->ODR ^= (1U << LED_REG_PIN);
}
