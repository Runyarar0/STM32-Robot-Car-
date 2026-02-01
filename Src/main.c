#include "lcd.h"
#include "keypad.h"
#include "ledbuzzer.h"
#include "comms.h"


//heartbeat interval for the G_G_G_ _ _G _G _ _ _ _
#define HEARTBEAT_INTERVAL 100

int main(void) {
	//initialising the lcd, motor, keypad and uart GPIOs
    lcd_init();
    led_buzzer_init();
    keypad_init();
    uart_init();

    //writing the initial message on the lcd for the master or controller board
    lcd_clear();
    lcd_print_string("Master Ready");

    //variable for the key that was pressed that will control the logic in comms.c
    char key;
    //tracker varoables for the heartbeat
    int heartbeat_step = 0;
    uint32_t last_heartbeat_time = 0;
    uint32_t ms_counter = 0;

    //setting up SysTick timer to generate a tick every 1ms
    SysTick->LOAD = 8000 - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (1) {
        //millisecond counter
        if (SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) {
            ms_counter++;
        }

        //G_G_G_ _ _G _G _ _ _ _ heartbeat , 1s represent G and 0s represent _
        static const int pattern[] = {1,0,1,0,1,0,0,0,1,0,1,0,0,0,0,0};
        //using the timer to track the time if it reaches 100ms check which heartbeat_step it is on
        //if the heart beat step is 1 then turn on the led on PA5
        if (ms_counter - last_heartbeat_time >= HEARTBEAT_INTERVAL) {
            if (pattern[heartbeat_step]){
                GPIOA->BSRR = (1 << 5);
            }
            else{
            	//else turn it off
                GPIOA->BSRR = (1 << (5 + 16));
            }
            //move to the next pattern
            heartbeat_step = (heartbeat_step + 1) % 16;
            last_heartbeat_time = ms_counter;
        }

        //checking if any of the keys were pressed
        if (keypad_key_pressed()) {

        	//get the key that was oressed
            key = keypad_getkey();

            char command = 0;
            lcd_clear();
            lcd_gotoXY(0, 0);
            //print out the key that was pressed
            lcd_print_string("Key: ");
            lcd_write_char(key);

            //mapping each keypad key to a UART command and LCD message that also correspinds to the comms.c control of the robot
            switch (key) {
                case '2':
                	command = 'w'; lcd_gotoXY(0,1);
                	lcd_print_string("Forward command sent");
                	break;
                case '8':
                	command = 'x'; lcd_gotoXY(0,1);
                	lcd_print_string("Backward command sent");
                	break;
                case '4':
                	command = 'a'; lcd_gotoXY(0,1);
                	lcd_print_string("Left command sent");
                	break;
                case '6':
                	command = 'd'; lcd_gotoXY(0,1);
                	lcd_print_string("Right command sent");
                	break;
                case '5':
                	command = 'y'; lcd_gotoXY(0,1);
                	lcd_print_string("Stop command sent");
                	break;
                case 'A':
                	command = 's'; lcd_gotoXY(0,1);
                	lcd_print_string("Spin command sent");
                	break;
                case '*':
                	command = 't'; lcd_gotoXY(0,1);
                	lcd_print_string("Self-Test started");
                	break;
                case '#':
                	command = 'h'; lcd_gotoXY(0,1);
                	lcd_print_string("Heartbeat toggle");
                	break;
                case '1':
                	command = '1'; lcd_gotoXY(0,1);
                	lcd_print_string("Headlight On");
                	break;
                case '7':
                	command = '7'; lcd_gotoXY(0,1);
                    lcd_print_string("Headlight Off");
                    break;

                default:
                    lcd_gotoXY(0,1);
                    lcd_print_string("Invalid key");
                    command = 0;
                    break;
            }
            //if a valid key was pressed , transmit it to the slave board via uart
            if (command) {
                uart_send_char(command);
                //make beeps everytime you send a valid command
                buzzer_beep(150);
                //turn on the headlight led for the master that shows that a command was transferred
                headlight_on();
            }
            //small delay to allow the headlight to shine between commands
            for (volatile int d = 0; d < 150000; d++);

            //turn off the headlight fr the master
            headlight_off();
        }
    }
}
