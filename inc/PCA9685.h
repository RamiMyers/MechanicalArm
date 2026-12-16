#ifndef PCA9685_H
#define PCA9685_H

#include "stm32f4xx.h"
#include "I2C.h"

// Slave Address
#define PCA9685_SADDR              0x40

// Registers
#define PCA9685_MODE1      0x00
#define PCA9685_PRE_SCALE  0xFE
#define PCA9685_LED0_ON_L  0x06
#define PCA9685_LED0_ON_H  0x07
#define PCA9685_LED0_OFF_L 0x08
#define PCA9685_LED0_OFF_H 0x09

// Register Values
#define PAC9685_MODE1_RESET    0x11 // Sleep & All-Call
#define PAC9685_MODE1_STARTUP  0x21 // Auto-Increment & All-Call
#define PCA9685_PRESCALE_VALUE 121  // 50 Hz

static inline void PCA9685_Init() {
    char data;
    I2C1_Init();

    // Reset
    data = PAC9685_MODE1_RESET;
    I2C1_Burst_Write(PCA9685_SADDR, PCA9685_MODE1, 1, &data);

    // Set Prescaler
    data = PCA9685_PRESCALE_VALUE;
    I2C1_Burst_Write(PCA9685_SADDR, PCA9685_PRE_SCALE, 1, &data);

    // Startup
    data = PAC9685_MODE1_STARTUP;
    I2C1_Burst_Write(PCA9685_SADDR, PCA9685_MODE1, 1, &data);
}

// Converts from us to pulse counts
static inline void PCA9685_SetPulse(int pulse_us) {
    char data[2];
    int pulse = (pulse_us * 4096 + 10000) / 20000;

    // Pack the 12-bit pulse into the HIGH & LOW OFF registers
    data[0] = pulse & 0xFF;
    data[1] = (pulse >> 8) & 0x0F;
    I2C1_Burst_Write(PCA9685_SADDR, PCA9685_LED0_OFF_L, 2, data);
}

#endif