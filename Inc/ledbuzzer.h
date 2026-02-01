#ifndef LED_BUZZER_H
#define LED_BUZZER_H

#include "stm32f0xx.h"

void led_buzzer_init(void);
void heartbeat_led_toggle(void);
void heartbeat_pattern(void);
void headlight_on(void);
void headlight_off(void);
void buzzer_on(void);
void buzzer_off(void);
void buzzer_beep(int duration_ms);

#endif
