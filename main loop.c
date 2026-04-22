#include "robot.h"
#include "motor.h"
#include "servo.h"
#include "ultrasonic.h"
#include "timer.h"

volatile uint32_t msTicks = 0;

RobotState state = STATE_FORWARD;
uint32_t right_dist = 0;
uint32_t left_dist = 0;
uint32_t distance = 0;
uint8_t direction = 0;

int main(void)
{
    GPIO_Init();
    TIM2_Init();
    TIM3_PWM_Init();
    TIM4_ServoPWM_Init();
    SysTick_Init();         

    Servo_Set(SERVO_CENTER);
    delay_ms(500);

    while(1)
    {
        switch(state)
        {
            case STATE_FORWARD:
                Move_Forward();
                distance = HCSR04_Read();

                if(distance > 0 && distance < OBSTACLE_DIST)
                    state = STATE_STOP;
                break;

            case STATE_STOP:
                Stop_Motors();
                delay_ms(100);
                state = STATE_REVERSE;
                break;

            case STATE_REVERSE:
                Move_Reverse();
                delay_ms(REVERSE_TIME_MS);
                Stop_Motors();
                delay_ms(50);
                state = STATE_SCAN_RIGHT;
                break;

            case STATE_SCAN_RIGHT:
                Servo_Set(SERVO_RIGHT);
                delay_ms(SERVO_DELAY_MS);
                right_dist = HCSR04_Read();
                state = STATE_SCAN_LEFT;
                break;

            case STATE_SCAN_LEFT:
                Servo_Set(SERVO_LEFT);
                delay_ms(SERVO_DELAY_MS);
                left_dist = HCSR04_Read();
                state = STATE_DECIDE;
                break;

            case STATE_DECIDE:
                Servo_Set(SERVO_CENTER);
                delay_ms(SERVO_DELAY_MS);

                // If both sides are blocked
                if (right_dist < OBSTACLE_DIST && left_dist < OBSTACLE_DIST)
                {
                    Move_Reverse();
                    delay_ms(REVERSE_TIME_MS);  
                    Stop_Motors();
                    delay_ms(100);
                    state = STATE_SCAN_RIGHT;    // go back to scanning
                }
                else
                {
                    // Normal decision
                    if(right_dist > left_dist)
                        direction = 2;  // right
                    else
                        direction = 1;  // left

                    state = STATE_TURN;
                }
                break;

            case STATE_TURN:
                if(direction == 1)
                    Turn_Left();
                else
                    Turn_Right();

                delay_ms(TURN_TIME_MS);    
                Stop_Motors();
                delay_ms(PAUSE_TIME_MS);   
                state = STATE_FORWARD;
                break;
        }
    }
}




