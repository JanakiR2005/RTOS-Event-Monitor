
#include "uart_reg.h"

#define UART_BAUDRATE 115200U
#define UART_APB1_CLOCK 42000000U

void UART_REG_Init(void)
{
    /* Enable GPIOA and USART2 clocks */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* Configure PA2 and PA3 for alternate function mode */
    GPIOA->MODER &= ~((3U << 4U) | (3U << 6U));
    GPIOA->MODER |=  ((2U << 4U) | (2U << 6U));

    /* Configure AF7 (USART2) */
    GPIOA->AFR[0] &= ~((0xFU << 8U) | (0xFU << 12U));
    GPIOA->AFR[0] |=  ((7U << 8U) | (7U << 12U));

    /* Configure push-pull, high speed, no pull */
    GPIOA->OTYPER &= ~((1U << 2U) | (1U << 3U));
    GPIOA->OSPEEDR |= ((3U << 4U) | (3U << 6U));
    GPIOA->PUPDR &= ~((3U << 4U) | (3U << 6U));

    /* Disable USART before configuration */
    USART2->CR1 = 0U;

    /* Configure baud rate: 115200 baud at 42 MHz APB1 */
    USART2->BRR = (UART_APB1_CLOCK + (UART_BAUDRATE / 2U))
                  / UART_BAUDRATE;

    /* 8 data bits, no parity, 1 stop bit */
    USART2->CR1 &= ~(USART_CR1_M | USART_CR1_PCE);
    USART2->CR2 &= ~USART_CR2_STOP;

    /* Enable transmitter and receiver */
    USART2->CR1 |= USART_CR1_TE | USART_CR1_RE;

    /* Enable USART2 */
    USART2->CR1 |= USART_CR1_UE;
}

void UART_REG_TransmitChar(uint8_t data)
{
    while (!(USART2->SR & USART_SR_TXE))
    {
    }

    USART2->DR = data;
}

void UART_REG_Transmit(const uint8_t *data, uint16_t length)
{
    for (uint16_t i = 0U; i < length; i++)
    {
        UART_REG_TransmitChar(data[i]);
    }

    while (!(USART2->SR & USART_SR_TC))
    {
    }
}

uint8_t UART_REG_ReceiveChar(void)
{
    while (!(USART2->SR & USART_SR_RXNE))
    {
    }

    return (uint8_t)(USART2->DR & 0xFFU);
}
