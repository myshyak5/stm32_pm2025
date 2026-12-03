#include "uart.h"
#include "stm32f10x.h"

void UART_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN |
                    RCC_APB2ENR_USART1EN;

    GPIOA->CRH &= ~(GPIO_CRH_CNF9 |
                    GPIO_CRH_MODE9 |
                    GPIO_CRH_CNF10 |
                    GPIO_CRH_MODE10);

    GPIOA->CRH |= GPIO_CRH_CNF9_1 |
                  GPIO_CRH_MODE9_0 |
                  GPIO_CRH_CNF10_1;

    GPIOA->ODR |= GPIO_ODR_ODR10;

    USART1->BRR = 72000000 / 9600;

    USART1->CR1 = USART_CR1_UE |
                  USART_CR1_TE |
                  USART_CR1_RE;
}

void UART_Write(uint8_t data)
{
    while ((USART1->SR & USART_SR_TXE) == 0);
    USART1->DR = data;
}

uint8_t UART_Read(void)
{
    while ((USART1->SR & USART_SR_RXNE) == 0);
    return USART1->DR;
}