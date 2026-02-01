#include "lcd.h"

// --- Internal delay helpers ---
static void delay(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 64000; j++) {
            asm("nop");
        }
    }
}

static void delay_ms(int t_ms) {
    for (int i = 0; i < t_ms; i++) {
        for (int j = 0; j < 1000; j++);
    }
}

// --- LCD pin mapping ---
// Data lines: PC0–PC7 = D0–D7
// Control pins: PC8 = RS, PC9 = RW, PC10 = E

// --- Low-level data writing ---
static void lcd_write_D0_D7(unsigned char data) {
    GPIOC->ODR &= 0xFF00;  // Clear lower 8 bits
    GPIOC->ODR |= data;    // Write 8-bit data
}

// --- Enable pulse ---
static void lcd_pulse_enable(void) {
    GPIOC->BSRR = (1UL << 10);       // E high
    delay_ms(1);
    GPIOC->BSRR = (1UL << (10 + 16)); // E low
    delay_ms(1);
}

// --- Command and data functions ---
void lcd_write_command(unsigned char command) {
    delay_ms(2);
    GPIOC->BSRR = (1UL << (8 + 16)); // RS = 0 (command)
    GPIOC->BSRR = (1UL << (9 + 16)); // RW = 0 (write)
    lcd_write_D0_D7(command);
    lcd_pulse_enable();
}

void lcd_write_char(unsigned char data) {
    delay_ms(2);
    GPIOC->BSRR = (1UL << 8);        // RS = 1 (data)
    GPIOC->BSRR = (1UL << (9 + 16)); // RW = 0 (write)
    lcd_write_D0_D7(data);
    lcd_pulse_enable();
}

// --- Initialization ---
void lcd_init(void) {
    // Enable GPIOC clock
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // Set PC0–PC10 as output
    for (int pin = 0; pin <= 10; pin++) {
        GPIOC->MODER &= ~(3UL << (pin * 2));
        GPIOC->MODER |=  (1UL << (pin * 2));  // Output mode
        GPIOC->OTYPER &= ~(1UL << pin);
        GPIOC->PUPDR  &= ~(3UL << (pin * 2));
    }

    delay_ms(20);
    lcd_write_command(0x38);  // 8-bit, 2-line, 5x8 dots
    lcd_write_command(0x0C);  // Display ON, Cursor OFF
    lcd_write_command(0x01);  // Clear display
    lcd_write_command(0x06);  // Entry mode: increment
}

// --- Utility functions ---
void lcd_clear(void) {
    lcd_write_command(0x01);
    lcd_write_command(0x02);
}

void lcd_gotoXY(uint8_t column, uint8_t row) {
    delay_ms(2);
    if (row == 0)
        lcd_write_command(0x80 + column);
    else if (row == 1)
        lcd_write_command(0xC0 + column);
}

void lcd_print_string(char *s) {
    while (*s != 0) {
        lcd_write_char(*s++);
    }
}
