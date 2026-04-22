#ifndef SERVO_H
#define SERVO_H

#include "stm32f407xx.h"

void Servo_Set(uint16_t pulse);
void Servo_SetAngle(uint8_t angle);

#endif

