#ifndef MOTOR_H
#define MOTOR_H

#include "stm32f407xx.h"

void GPIO_Init(void);
void PWM_SetDuty(uint8_t ch, uint16_t duty);
void Move_Forward(void);
void Move_Reverse(void);
void Turn_Left(void);
void Turn_Right(void);
void Stop_Motors(void);

#endif

 