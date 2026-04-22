#ifndef TIMER_H
#define TIMER_H

#include "stm32f407xx.h"

void SysTick_Init(void);
void delay_ms(uint32_t t);
void TIM2_Init(void);
void TIM3_PWM_Init(void);
void TIM4_ServoPWM_Init(void);

#endif

