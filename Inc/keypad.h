#ifndef keypad

#define keypad
#include <stdint.h>

#define KEYPAD_ROWS 4
#define KEYPAD_COLS 4
#define NO_KEY 0

void keypad_init(void);
char keypad_scan(void);
uint8_t keypad_key_pressed(void);
char keypad_getkey(void);

#endif
