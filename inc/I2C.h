#ifndef I2C_H
#define I2C_H

#include "stm32f4xx.h"

#define I2C_100KHZ 80
#define I2C_TRISE 17

// PB8 (D15) - SCL
// PB9 (D14) - SDA
static inline void I2C1_Init(void) {
    // Enable RCC on I2C1 
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    // Enable RCC on GPIOB
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    // Configure PB8 & PB9 for Open-Drain
    GPIOB->OTYPER |= GPIO_OTYPER_OT8;
    GPIOB->OTYPER |= GPIO_OTYPER_OT9;

    // Enable Pull-Up Resistor on PB8 & PB9
    GPIOB->PUPDR |=  GPIO_PUPDR_PUPD8_0;
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD8_1;
    GPIOB->PUPDR |=  GPIO_PUPDR_PUPD9_0;
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD9_1;

    // Configure PB8 for AF
    GPIOB->MODER &= ~GPIO_MODER_MODE8_0;
    GPIOB->MODER |=  GPIO_MODER_MODE8_1;
    // Configure PB9 for AF
    GPIOB->MODER &= ~GPIO_MODER_MODE9_0;
    GPIOB->MODER |=  GPIO_MODER_MODE9_1;

    // Configure PB8 for AF4 (I2C1_SCL)
    GPIOB->AFR[1] &= ~(1U << 0);
    GPIOB->AFR[1] &= ~(1U << 1);
    GPIOB->AFR[1] |=  (1U << 2);
    GPIOB->AFR[1] &= ~(1U << 3);

    // Configure PB9 for AF4 (I2C1_SDA)
    GPIOB->AFR[1] &= ~(1U << 4);
    GPIOB->AFR[1] &= ~(1U << 5);
    GPIOB->AFR[1] |=  (1U << 6);
    GPIOB->AFR[1] &= ~(1U << 7);

    // Reset I2C1
    I2C1->CR1 |=  I2C_CR1_SWRST;
    // Exit Reset
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    // Set Peripheral Clock to 16 MHz
    I2C1->CR2 |= (1U << 4);

    // Set I2C1 to Standard Mode, 100 KHz
    I2C1->CCR = I2C_100KHZ;
    // Set Rise Time
    I2C1->TRISE = I2C_TRISE;

    // Enable I2C1
    I2C1->CR1 |= I2C_CR1_PE;
}

static inline void I2C1_Burst_Write(char saddr, char maddr, int n, char* data) {
    volatile int tmp;

    // Wait until bus is not busy
    while (I2C1->SR2 & I2C_SR2_BUSY); 

    // Generate Start
    I2C1->CR1 |= I2C_CR1_START;

    // Wait until start flag is set
    while (!(I2C1->SR1 & I2C_SR1_SB));

    // Transmit Slave Address
    I2C1->DR = saddr << 1;

    // Wait until address flag is set
    while (!(I2C1->SR1 & I2C_SR1_ADDR));

    // Clear Address Flag
    tmp = I2C1->SR2;

    // Wait until data register is empty
    while (!(I2C1->SR1 & I2C_SR1_TXE));

    // Send Memory Address
    I2C1->DR = maddr;

    // Send n-bytes of data
    for (int i = 0; i < n; i++) {
        // Wait until data register is empty
        while (!(I2C1->SR1 & I2C_SR1_TXE));
        // Transmit byte of data
        I2C1->DR = *data++;
    }
    
    // Wait until transfer is finished
    while (!(I2C1->SR1 & I2C_SR1_BTF));

    // Generate Stop
    I2C1->CR1 |= I2C_CR1_STOP;
}

#endif