#include "comms.h"
#include "main.h"

#ifdef MASTER_DEVICE
#include "lcd.h"
#include "led_buzzer.h"
#include <stdio.h>
#endif

#ifdef SLAVE_DEVICE
#include "motor.h"
#include "lcd.h"
#include "led_buzzer.h"
#include <stdio.h>
extern int heartbeat_active;
#endif

#define MASTER_DEVICE

/******************************************************************************
 * UART Initialization (PA9 = TX, PA10 = RX, USART1)
 ******************************************************************************/
void uart_init(void) {
    // Enable GPIOA and USART1 clocks
    RCC->AHBENR  |= RCC_AHBENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // Set PA9 (TX) and PA10 (RX) to Alternate Function (AF1 for USART1)
    GPIOA->MODER &= ~(GPIO_MODER_MODER9 | GPIO_MODER_MODER10);
    GPIOA->MODER |=  (GPIO_MODER_MODER9_1 | GPIO_MODER_MODER10_1);  // Alternate function mode

    GPIOA->AFR[1] &= ~((0xF << ((9 - 8) * 4)) | (0xF << ((10 - 8) * 4))); // Clear bits
    GPIOA->AFR[1] |=  ((1 << ((9 - 8) * 4)) | (1 << ((10 - 8) * 4)));     // AF1 = USART1

    // USART1 Configuration
    // Assuming 8 MHz clock → Baud = 9600
    USART1->BRR = 0x341;
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE; // Enable TX, RX, UART
}

/******************************************************************************
 * UART Send and Receive Functions
 ******************************************************************************/
void uart_send_char(char c) {
    while (!(USART1->ISR & USART_ISR_TXE)); // Wait until TX empty
    USART1->TDR = c;
}

char uart_receive_char(void) {
    while (!(USART1->ISR & USART_ISR_RXNE)); // Wait until data received
    return (char)(USART1->RDR & 0xFF);
}

void uart_send_string(const char *str) {
    while (*str) {
        uart_send_char(*str++);
    }
}

/******************************************************************************
 * MASTER SIDE: Optional status display and buzzer feedback
 ******************************************************************************/
#ifdef MASTER_DEVICE

// Master only sends commands (keypad → UART)
void uart_master_send_command(char command, const char *lcd_msg) {
    uart_send_char(command);
    lcd_clear();
    lcd_print(lcd_msg);
    buzzer_beep(120); // Beep on send
}

#endif

/******************************************************************************
 * SLAVE SIDE: Handle incoming commands
 ******************************************************************************/
#ifdef SLAVE_DEVICE

void uart_handle_command(char cmd) {
    lcd_clear();

    switch (cmd) {
        case 'w':
            forward();
            headlight_on();
            buzzer_off();
            lcd_print("Moving Forward");
            uart_send_char('F');
            break;

        case 'x':
            backward();
            headlight_off();
            buzzer_beep(200);
            lcd_print("Moving Backward");
            uart_send_char('B');
            break;

        case 'a':
            left();
            lcd_print("Turning Left");
            uart_send_char('L');
            break;

        case 'd':
            right();
            lcd_print("Turning Right");
            uart_send_char('R');
            break;

        case 's':
            stop();
            headlight_off();
            buzzer_off();
            lcd_print("Stopped");
            uart_send_char('O');
            break;

        case 's':
            spin();
            lcd_print("Spinning");
            uart_send_char('S');
            break;

        case 't':
            lcd_print("Self-Test Mode");
            buzzer_beep(150);
            headlight_on(); delayy(300);
            headlight_off(); delayy(300);
            spin(); delayy(400);
            stop();
            uart_send_char('T');
            break;

        case 'h':
            heartbeat_active = !heartbeat_active;
            lcd_print("Heartbeat toggled");
            uart_send_char('H');
            break;

        default:
            lcd_print("Unknown Command");
            uart_send_char('?');
            break;
    }
}

#endif
