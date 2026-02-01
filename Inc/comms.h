#ifndef COMMS_H
#define COMMS_H

#include "stm32f0xx.h"

// ===== UART Function Prototypes =====
void uart_init(void);
void uart_send_char(char c);
char uart_receive_char(void);
void uart_send_string(const char *str);

// ===== Command Handler =====
void uart_handle_command(char cmd);

#endif
