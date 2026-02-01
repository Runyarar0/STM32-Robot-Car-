#include "motor.h"
#include "main.h"

void delayy(int t){
    for (int i = 0; i < t; i++)
        for (int j = 0; j < 64000; j++)
            asm("nop");
}
//Gpio pins are PA0 , PA1 , PA5 PA6 PA7 PA8 PA9 PA11

//initialising motor GPIO pins
void motor_gpio_init(void) {

    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    //setting the gpio pins to output , push-pull and no PUPD
    uint8_t pins[] = {0,1,5,6,7,8,9,11};
    for (int i = 0; i < 8; i++) {
        uint8_t pin = pins[i];
        GPIOA->MODER &= ~(0x3 << (pin * 2));
        GPIOA->MODER |=  (0x1 << (pin * 2));
        GPIOA->OTYPER &= ~(1 << pin);
        GPIOA->PUPDR  &= ~(0x3 << (pin * 2));
    }
    //motor function to stop the movement of the motors
    stop();
}

//stop all motors
void stop() {
	//setting their bits to 0 by assigning values
    GPIOA->BSRR = (1 << (RF1+16)) | (1 << (RF2+16)) |
                  (1 << (RB1+16)) | (1 << (RB2+16)) |
                  (1 << (LF1+16)) | (1 << (LF2+16)) |
                  (1 << (LB1+16)) | (1 << (LB2+16));

}



//move forward
void forward() {
	//first stop all the motors momentarily to prevent movement mismatch for differnet movement transitions
    stop();
    //make all motors move in the same direction
    GPIOA->BSRR = (1<<RF1) | (1<<RB1) | (1<<LF1) | (1<<LB1);


}

//move backward
void backward() {
	//first stop all the motors momentarily to prevent movement mismatch for differnet movement transitions
    stop();
    //make all motors move in the same direction
    GPIOA->BSRR = (1<<RF2) | (1<<RB2) | (1<<LF2) | (1<<LB2);
}

//turn left
void left() {
	//first stop all the motors momentarily to prevent movement mismatch for differnet movement transitions
    stop();
    //these are the right wheels MOVING FORWARD
    GPIOA->BSRR = (1<<RF1) | (1<<RB1);
    //these are the left wheels LET THEM TURN BACKWARDS
    GPIOA->BSRR= (1<<LF2) | (1<<LB2);
}



//turn right
void right() {
	//first stop all the motors momentarily to prevent movement mismatch for differnet movement transitions
    stop();
    //left wheels turn forward
    GPIOA->BSRR = (1<<LF1) | (1<<LB1);
    //right wheels turn backward
    GPIOA->BSRR = (1<<RF2) | (1<<RB2);

}


//spinning
void spin() {
	//first stop all the motors momentarily to prevent movement mismatch for differnet movement transitions
    stop();
    //left wheels turn forward
    GPIOA->BSRR = (1<<LF1) | (1<<LB1);
    //right wheels turn backward
    GPIOA->BSRR = (1<<RF2) | (1<<RB2);
}
