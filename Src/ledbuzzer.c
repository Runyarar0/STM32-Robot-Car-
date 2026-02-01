#include "ledbuzzer.h"

// Define pins (you can modify if your connections differ)
#define HEARTBEAT_PIN   5   // e.g. onboard LED on PA5 (Nucleo default)
#define HEADLIGHT_PIN   6   // headlamp LED on PA6
#define BUZZER_PIN      7   // buzzer on PA7

// Simple software delay
static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 800; i++) __NOP();
}

void led_buzzer_init(void) {
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN; // Enable GPIOA clock

    // Set pins as output
    GPIOA->MODER &= ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER6 | GPIO_MODER_MODER7);
    GPIOA->MODER |= (GPIO_MODER_MODER5_0 | GPIO_MODER_MODER6_0 | GPIO_MODER_MODER7_0);

    // Default OFF
    GPIOA->BSRR = (1 << (HEARTBEAT_PIN + 16)) | (1 << (HEADLIGHT_PIN + 16)) | (1 << (BUZZER_PIN + 16));
}

/* -----------------------------------
   HEARTBEAT LED FUNCTIONS
----------------------------------- */
void heartbeat_led_toggle(void) {
    GPIOA->ODR ^= (1 << HEARTBEAT_PIN);
}

void heartbeat_pattern(void) {
    // Pattern: G_G_G_ _ _G _G _ _ _ _ (each G or - = 100ms)
    // 1 = ON for 100ms, 0 = OFF for 100ms
    int pattern[] = {1,0,1,0,1,0,0,0,1,0,1,0,0,0,0,0};
    for (int i = 0; i < 16; i++) {
        if (pattern[i]) GPIOA->BSRR = (1 << HEARTBEAT_PIN);
        else GPIOA->BSRR = (1 << (HEARTBEAT_PIN + 16));
        delay_ms(100);
    }
}

/* -----------------------------------
   HEADLIGHT CONTROL
----------------------------------- */
void headlight_on(void) {
    GPIOA->BSRR = (1 << HEADLIGHT_PIN);
}

void headlight_off(void) {
    GPIOA->BSRR = (1 << (HEADLIGHT_PIN + 16));
}

/* -----------------------------------
   BUZZER CONTROL
----------------------------------- */
void buzzer_on(void) {
    GPIOA->BSRR = (1 << BUZZER_PIN);
}

void buzzer_off(void) {
    GPIOA->BSRR = (1 << (BUZZER_PIN + 16));
}

void buzzer_beep(int duration_ms) {
    buzzer_on();
    delay_ms(duration_ms);
    buzzer_off();
}
