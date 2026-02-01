#ifndef motor
#define motor

#include <stdint.h>

//motor pin definitions
#define RF1 5
#define RF2 6
#define RB1 7
#define RB2 9
#define LF1 8
#define LF2 13
#define LB1 0
#define LB2 1

//function prototypes
void motor_gpio_init(void);
void forward(void);
void backward(void);
void left(void);
void right(void);
void spin(void);
void stop_all(void);
void delayy(int t);

#endif
