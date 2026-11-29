#include <stdint.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/timer.h>
#include <libopencm3/cm3/nvic.h>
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
    gpio_clear(GPIOA, GPIO4);
    gpio_clear(GPIOA, GPIO1);

    SPI1_Write(cmd);

    gpio_set(GPIOA, GPIO4);
}

void display_data(uint8_t data) {
    gpio_clear(GPIOA, GPIO4);
    gpio_set(GPIOA, GPIO1);

    SPI1_Write(data);

    gpio_set(GPIOA, GPIO4);
}

void display_init(void) {
    gpio_clear(GPIOA, GPIO2);

    for (volatile uint32_t i = 0; i < 100000; i++) {
        __asm volatile ("nop");
    }

    gpio_set(GPIOA, GPIO2);

    for (volatile uint32_t i = 0; i < 100000; i++) {
        __asm volatile ("nop");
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
    rcc_periph_clock_enable(RCC_TIM1);
    rcc_periph_reset_pulse(RST_TIM1);

    timer_set_mode(TIM1,
                   TIM_CR1_CKD_CK_INT,
                   TIM_CR1_CMS_EDGE,
                   TIM_CR1_DIR_UP);

    timer_set_prescaler(TIM1, 7200 - 1);
    timer_disable_preload(TIM1);
    timer_set_period(TIM1, 10000 - 1);

    timer_generate_event(TIM1, TIM_EGR_UG);
    timer_clear_flag(TIM1, TIM_SR_UIF);

    timer_enable_irq(TIM1, TIM_DIER_UIE);

    nvic_clear_pending_irq(NVIC_TIM1_UP_IRQ);
    nvic_enable_irq(NVIC_TIM1_UP_IRQ);

    timer_enable_counter(TIM1);
}

void tim1_up_isr(void) {
    if (timer_get_flag(TIM1, TIM_SR_UIF)) {
        timer_clear_flag(TIM1, TIM_SR_UIF);

        digit = (digit + 1) % 10;

        display_digit(digit);
    }
}

int main(void) {
    rcc_clock_setup_pll(
        &rcc_hse_configs[RCC_CLOCK_HSE8_72MHZ]
    );

    SPI1_Init();

    display_init();
    display_clear();
    display_digit(0);

    TIM1_Init();

    while (1) {
        __asm volatile ("nop");
    }
}
