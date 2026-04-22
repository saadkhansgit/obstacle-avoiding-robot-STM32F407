#include "servo.h"

void Servo_Set(uint16_t pulse)
{
    TIM4->CCR3 = pulse;
}

void Servo_SetAngle(uint8_t angle)
{
    TIM4->CCR3 = 500 + ((uint32_t)angle * 2000) / 180;
}

