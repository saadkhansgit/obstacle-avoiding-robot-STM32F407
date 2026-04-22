#include "motor.h"
#include "robot.h"

void GPIO_Init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIODEN;

    GPIOA->MODER &= ~0xFF;
    GPIOA->MODER |= 0x55;

    GPIOA->MODER |= (2<<12) | (2<<14);
    GPIOA->AFR[0] |= (2<<24) | (2<<28);

    GPIOA->MODER |= (1<<(8*2));
    GPIOA->MODER &= ~(3<<(9*2));

    GPIOD->MODER |= (2<<(14*2));
    GPIOD->AFR[1] |= (2<<24);
}

void PWM_SetDuty(uint8_t ch, uint16_t duty)
{
    if(duty > 1000) duty = 1000;
    if(ch == 1) TIM3->CCR1 = duty;
    else if(ch == 2) TIM3->CCR2 = duty;
}

void Move_Forward(void)
{
    GPIOA->ODR &= ~0xF;
    GPIOA->ODR |= 0x6;
    PWM_SetDuty(1, MOTOR_SPEED);//Adjusted PWM to avoid robot deviation in forward moving
    PWM_SetDuty(2, MOTOR_SPEED);
}

void Move_Reverse(void)
{
    GPIOA->ODR &= ~0xF;
    GPIOA->ODR |= 0x9;
    PWM_SetDuty(1, REVERSE_SPEED);
    PWM_SetDuty(2, REVERSE_SPEED);
}

void Turn_Left(void)
{
    GPIOA->ODR &= ~0xF;
    GPIOA->ODR |= 0xA;
    PWM_SetDuty(1, TURN_SLOW);
    PWM_SetDuty(2, TURN_FAST);
}

void Turn_Right(void)
{
    GPIOA->ODR &= ~0xF;
    GPIOA->ODR |= 0x5;
    PWM_SetDuty(1, TURN_FAST);
    PWM_SetDuty(2, TURN_SLOW);
}

void Stop_Motors(void)
{
    GPIOA->ODR &= ~0xF;
    PWM_SetDuty(1, 0);
    PWM_SetDuty(2, 0);
}


