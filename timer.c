#include "timer.h"
#include "robot.h"

void SysTick_Init(void)
{
    SysTick->LOAD = 16000;
    SysTick->VAL = 0;
    SysTick->CTRL = 0x07;
}

void SysTick_Handler(void)
{
    msTicks++;
}

void delay_ms(uint32_t t)
{
    uint32_t start = msTicks;
    while(msTicks - start < t);
}

void TIM2_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->PSC = 15;
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CR1 |= TIM_CR1_CEN;
}

void TIM3_PWM_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    TIM3->PSC = 15;
    TIM3->ARR = 999;
    TIM3->CCMR1 |= (6<<4) | (6<<12);
    TIM3->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM3->CR1 |= TIM_CR1_CEN;
}

void TIM4_ServoPWM_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    TIM4->PSC = 15;
    TIM4->ARR = 19999;
    TIM4->CCMR2 |= (6<<4);
    TIM4->CCER |= TIM_CCER_CC3E;
    TIM4->CR1 |= TIM_CR1_CEN;
}

