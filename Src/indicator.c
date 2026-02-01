#include "indicator.h"

#define LEFT1_PIN   8
#define LEFT2_PIN   9
#define RIGHT1_PIN  10
#define RIGHT2_PIN  11

static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 800; i++) __NOP();
}

void arrow_led_init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

    GPIOB->MODER &= ~(GPIO_MODER_MODER8 | GPIO_MODER_MODER9 |
                      GPIO_MODER_MODER10 | GPIO_MODER_MODER11);
    GPIOB->MODER |=  (GPIO_MODER_MODER8_0 | GPIO_MODER_MODER9_0 |
                      GPIO_MODER_MODER10_0 | GPIO_MODER_MODER11_0);

    GPIOB->BSRR = (1 << (LEFT1_PIN + 16)) | (1 << (LEFT2_PIN + 16)) |
                  (1 << (RIGHT1_PIN + 16)) | (1 << (RIGHT2_PIN + 16));
}

void arrow_all_off(void) {
    GPIOB->BSRR = (1 << (LEFT1_PIN + 16)) | (1 << (LEFT2_PIN + 16)) |
                  (1 << (RIGHT1_PIN + 16)) | (1 << (RIGHT2_PIN + 16));
}

void arrow_left_sequence(void) {
    GPIOB->BSRR = (1 << LEFT1_PIN);
    delay_ms(200);
    GPIOB->BSRR = (1 << (LEFT1_PIN + 16));

    GPIOB->BSRR = (1 << LEFT2_PIN);
    delay_ms(200);
    GPIOB->BSRR = (1 << (LEFT2_PIN + 16));
}

void arrow_right_sequence(void) {
    GPIOB->BSRR = (1 << RIGHT1_PIN);
    delay_ms(200);
    GPIOB->BSRR = (1 << (RIGHT1_PIN + 16));

    GPIOB->BSRR = (1 << RIGHT2_PIN);
    delay_ms(200);
    GPIOB->BSRR = (1 << (RIGHT2_PIN + 16));
}
