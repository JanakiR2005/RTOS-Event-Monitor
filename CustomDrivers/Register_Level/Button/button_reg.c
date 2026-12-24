
#include "button_reg.h"

void BUTTON_REG_Init(void)
{
    /* Enable GPIOC and SYSCFG clocks */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    /* Configure PC13 as input */
    GPIOC->MODER &= ~(3U << (BUTTON_REG_PIN * 2U));

    /* No pull-up or pull-down */
    GPIOC->PUPDR &= ~(3U << (BUTTON_REG_PIN * 2U));

    /* Route EXTI13 to GPIOC */
    SYSCFG->EXTICR[3] &= ~(0xFU << 4U);
    SYSCFG->EXTICR[3] |=  (0x2U << 4U);

    /* Configure rising-edge trigger */
    EXTI->RTSR |= (1U << BUTTON_REG_PIN);
    EXTI->FTSR &= ~(1U << BUTTON_REG_PIN);

    /* Unmask EXTI13 */
    EXTI->IMR |= (1U << BUTTON_REG_PIN);

    /* Clear any pending interrupt */
    EXTI->PR = (1U << BUTTON_REG_PIN);

    /* Set priority to 5 and enable EXTI15_10 IRQ */
    NVIC->IP[40] = (5U << 4U);
    NVIC->ISER[1] = (1U << 8U);
}

uint8_t BUTTON_REG_Read(void)
{
    return (uint8_t)((GPIOC->IDR >> BUTTON_REG_PIN) & 1U);
}
