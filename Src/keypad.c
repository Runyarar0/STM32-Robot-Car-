#include "keypad.h"
#include "main.h"

//rows PB0 , PB1, PB2 PB3
#define ROW0    0
#define ROW1    1
#define ROW2    2
#define ROW3    3

//columns PB4 , PB13, PB6 PB7
#define COL0    4
#define COL1    13
#define COL2    6
#define COL3    7

//keypad map which will be used to deduce which key was pressed
static const char keypad_map[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

//delay


static void delay_ms(int t_ms) {
    for (int i = 0; i < t_ms; i++)
        for (volatile int j = 0; j < 12000; j++);
}

//initialising the the keypad GPIOS for rows and colums , rows are output and cols are inpyts
void keypad_init(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

    //setting the mode for rows as outputs 01
    for (int i = ROW0; i <= ROW3; i++) {
        GPIOB->MODER &= ~(3 << (i * 2));
        GPIOB->MODER |=  (1 << (i * 2));
        GPIOB->OTYPER &= ~(1 << i);
        GPIOB->BSRR = (1 << i);
    }

    //setting the mode for cols as inputs 00
    uint8_t col_pins[] = {COL0, COL1, COL2, COL3};
    for (int i = 0; i < 4; i++) {
        uint8_t pin = col_pins[i];
        GPIOB->MODER &= ~(3 << (pin * 2));
        GPIOB->PUPDR &= ~(3 << (pin * 2));
        GPIOB->PUPDR |=  (1 << (pin * 2));
    }
}

char keypad_scan(void)
{
    uint8_t row_pins[] = {ROW0, ROW1, ROW2, ROW3};
    uint8_t col_pins[] = {COL0, COL1, COL2, COL3};

    for (int row = 0; row < KEYPAD_ROWS; row++) {

        //setting all rows as high and will set each low to iterate and find the row with the key that got pressed
        for (int i = 0; i < KEYPAD_ROWS; i++){
            GPIOB->BSRR = (1 << row_pins[i]);
        }
        //for the current row we are on make it low and iterate over the columns
        GPIOB->BRR = (1 << row_pins[row]);
        //small delay for stability
        for (volatile int d = 0; d < 1000; d++);

        //iteratin over each columsn for a pressed key
        for (int col = 0; col < KEYPAD_COLS; col++) {
        	//active low , so when the button is pressed then the output is low
            if (!(GPIOB->IDR & (1 << col_pins[col]))) {
                GPIOB->BSRR = (1 << row_pins[row]);
                //returning the keypsd value
                return keypad_map[row][col];
            }
        }
    }
    //resetting all rows
    for (int i = 0; i < KEYPAD_ROWS; i++){
        GPIOB->BSRR = (1 << row_pins[i]);
    }
    return NO_KEY;
}

//checking if any keyy on the keypad is pressed , if a key is pressed return 1
//else return 0 for no key is pressed
uint8_t keypad_key_pressed(void)
{
    uint8_t col_pins[] = {COL0, COL1, COL2, COL3};
    GPIOB->BRR = (1 << ROW0) | (1 << ROW1) | (1 << ROW2) | (1 << ROW3);

    for (int i = 0; i < 4; i++) {
    	//if a column is low in the current row then a key pressed return a 1
        if (!(GPIOB->IDR & (1 << col_pins[i]))) {
            GPIOB->BSRR = (1 << ROW0) | (1 << ROW1) | (1 << ROW2) | (1 << ROW3);
            return 1;
        }
    }
    //else no key is presssed , reset the rows
    GPIOB->BSRR = (1 << ROW0) | (1 << ROW1) | (1 << ROW2) | (1 << ROW3);
    return 0;
}


//returning the pressed key
char keypad_getkey(void)
{

    char key = NO_KEY;
    //wait for a key to pressed
    while (!keypad_key_pressed());
    //debounce delay
    delay_ms(5);
    //getting the pressed key
    key = keypad_scan();
    //wait for the key to be releaxsed then debounce and finally return the key
    while (keypad_key_pressed());
    delay_ms(5);
    return key;
}
