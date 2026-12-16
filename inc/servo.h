#ifndef SERVO_H
#define SERVO_H

#include "PCA9685.h"

// PWM Frequency = 50 Hz = 20 ms
// 0.5 ms = 0 degrees = 2.5% duty cycle
// 2.5 ms = 180 degrees = 12.5% duty cycle

#define POT_MIN 0
#define POT_MAX 4095
#define ANGLE_MIN 0
#define ANGLE_MAX 180
#define PULSE_MIN 500
#define PULSE_MAX 2500

// Linear Map Helper Function
static inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Initializes PCA9685 Driver
static inline void ServoInit(void) {
    PCA9685_Init();
}

// Maps an angle between 0 - 180 degrees to a duty cycle of 500 us - 2500 us
static inline void ServoSetAngle(unsigned angle) {
    PCA9685_SetPulse(map(angle, ANGLE_MIN, ANGLE_MAX, PULSE_MIN, PULSE_MAX));
}

#endif