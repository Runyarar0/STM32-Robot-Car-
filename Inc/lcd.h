#ifndef LCD_H
#define LCD_H

#include "stm32f0xx.h"
#include <stdint.h>

void lcd_init(void);
void lcd_clear(void);
void lcd_gotoXY(uint8_t column, uint8_t row);
void lcd_write_char(unsigned char data);
void lcd_write_command(unsigned char command);
void lcd_print_string(char *s);

#endif
