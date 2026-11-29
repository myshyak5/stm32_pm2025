#include <stdint.h>
#include "stm32f10x.h"
#include "spi1.h"

#define FONT_WIDTH 5

const uint8_t font[10][FONT_WIDTH] = {
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x62, 0x51, 0x49, 0x49, 0x46}, // 2
    {0x22, 0x41, 0x49, 0x49, 0x36}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x2F, 0x49, 0x49, 0x49, 0x31}, // 5
    {0x3E, 0x49, 0x49, 0x49, 0x32}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x26, 0x49, 0x49, 0x49, 0x3E}  // 9
};

uint8_t digit = 0;

void display_cmd(uint8_t cmd) {
    GPIOA->ODR &= ~GPIO_ODR_ODR4;
    GPIOA->ODR &= ~GPIO_ODR_ODR1;

    SPI1_Write(cmd);

    while (!(SPI1->SR & SPI_SR_TXE));
    while (SPI1->SR & SPI_SR_BSY);

    GPIOA->ODR |= GPIO_ODR_ODR4;
}

void display_data(uint8_t data) {
    GPIOA->ODR &= ~GPIO_ODR_ODR4;
    GPIOA->ODR |= GPIO_ODR_ODR1;

    SPI1_Write(data);

    while (!(SPI1->SR & SPI_SR_TXE));
    while (SPI1->SR & SPI_SR_BSY);

    GPIOA->ODR |= GPIO_ODR_ODR4;
}

void display_init(void) {
    GPIOA->ODR &= ~GPIO_ODR_ODR2;

    for (volatile uint32_t i = 0; i < 100000; i++) {
        __NOP();
    }

    GPIOA->ODR |= GPIO_ODR_ODR2;

    for (volatile uint32_t i = 0; i < 100000; i++) {
        __NOP();
    }

    display_cmd(0xAE);

    display_cmd(0xD5);
    display_cmd(0x80);

    display_cmd(0xA8);
    display_cmd(0x3F);

    display_cmd(0xD3);
    display_cmd(0x00);

    display_cmd(0x40);

    display_cmd(0x8D);
    display_cmd(0x14);

    display_cmd(0x20);
    display_cmd(0x00);

    display_cmd(0xA1);
    display_cmd(0xC8);

    display_cmd(0xDA);
    display_cmd(0x12);

    display_cmd(0x81);
    display_cmd(0x7F);

    display_cmd(0xD9);
    display_cmd(0xF1);

    display_cmd(0xDB);
    display_cmd(0x40);

    display_cmd(0xA4);
    display_cmd(0xA6);

    display_cmd(0xAF);
}

void display_clear(void) {
    display_cmd(0x21);
    display_cmd(0x00);
    display_cmd(0x7F);

    display_cmd(0x22);
    display_cmd(0x00);
    display_cmd(0x07);

    for (uint16_t i = 0; i < 1024; i++) {
        display_data(0x00);
    }
}

void display_digit(uint8_t digit) {
    display_cmd(0x21);
    display_cmd(61);
    display_cmd(65);

    display_cmd(0x22);
    display_cmd(3);
    display_cmd(3);

    for (uint8_t i = 0; i < FONT_WIDTH; i++) {
        display_data(font[digit][i]);
    }
}

void TIM1_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

    RCC->APB2RSTR |= RCC_APB2RSTR_TIM1RST;
    RCC->APB2RSTR &= ~RCC_APB2RSTR_TIM1RST;

    TIM1->PSC = 7200 - 1;
    TIM1->ARR = 10000 - 1;

    TIM1->EGR = TIM_EGR_UG;
    TIM1->SR = 0;

    TIM1->DIER |= TIM_DIER_UIE;

    NVIC_ClearPendingIRQ(TIM1_UP_IRQn);
    NVIC_EnableIRQ(TIM1_UP_IRQn);

    TIM1->CR1 |= TIM_CR1_CEN;
}

void tim1_up_isr(void) {
    if (TIM1->SR & TIM_SR_UIF) {
        TIM1->SR &= ~TIM_SR_UIF;

        digit = (digit + 1) % 10;

        display_digit(digit);
    }
}

int main(void) {
    SystemInit();

    SPI1_Init();

    display_init();
    display_clear();
    display_digit(0);

    TIM1_Init();

    while (1) {
        __NOP();
    }
}