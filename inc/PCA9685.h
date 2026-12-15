#ifndef PCA9685_H
#define PCA9685_H

#include "stm32f4xx.h"

#define SADDR      0x40
#define MODE1      0x00
#define PRE_SCALE  0xFE
#define LED0_ON_L  0x06
#define LED0_ON_H  0x07
#define LED0_OFF_L 0x08
#define LED0_OFF_H 0x09

#define PRESCALE_VALUE 121 // 50 Hz

static inline void PCA9685_Init() {

}

#endif