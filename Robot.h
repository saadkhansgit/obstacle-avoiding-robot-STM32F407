#ifndef ROBOT_H
#define ROBOT_H

#include "stm32f407xx.h"

/* ================= DEFINES ================= */
#define MOTOR_SPEED     500       
#define TURN_FAST       500
#define TURN_SLOW       450
#define REVERSE_SPEED   500

#define OBSTACLE_DIST   20
#define SERVO_DELAY_MS  950
#define REVERSE_TIME_MS 750
#define TURN_TIME_MS    500 
#define PAUSE_TIME_MS   1000

#define SERVO_LEFT      500
#define SERVO_CENTER    1500
#define SERVO_RIGHT     2500

typedef enum {
    STATE_FORWARD,
    STATE_STOP,
    STATE_REVERSE,
    STATE_SCAN_RIGHT,
    STATE_SCAN_LEFT,
    STATE_DECIDE,
    STATE_TURN
} RobotState;

extern volatile uint32_t msTicks;
extern RobotState state;
extern uint32_t right_dist;
extern uint32_t left_dist;
extern uint32_t distance;
extern uint8_t direction;

#endif

