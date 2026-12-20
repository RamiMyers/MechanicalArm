#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include "stm32f4xx.h"

void ADC_Init() {
    // Enable Clock for GPIOA
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // Configure PA0 (A0), PA1 (A1), and PA4 (A2) to Analog Mode
    GPIOA->MODER |= (GPIO_MODER_MODE0_0 | GPIO_MODER_MODE0_1);
    GPIOA->MODER |= (GPIO_MODER_MODE1_0 | GPIO_MODER_MODE1_1);
    GPIOA->MODER |= (GPIO_MODER_MODE4_0 | GPIO_MODER_MODE4_1);
    
    // Enable Clock for ADC1
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // Clear Channel Select
    ADC1->SQR3 &= ~ADC_SQR3_SQ1;

    // Set Conversion Sequence Length
    ADC1->SQR1 = 0U;

    // Enable ADC
    ADC1->CR2 |= ADC_CR2_ADON;

    // Disable Continuous Conversion
    ADC1->CR2 &= ~ADC_CR2_CONT;
}

uint32_t ADC_Read(unsigned channel) {
    // Clear Channel Select
    ADC1->SQR3 &= ~ADC_SQR3_SQ1;
    // Select ADC Channel
    ADC1->SQR3 |= (channel << ADC_SQR3_SQ1_Pos);
    // Start Conversion
    ADC1->CR2 |= ADC_CR2_SWSTART;

    // Wait for EOC Flag
    while (!(ADC1->SR & ADC_SR_EOC));

    // Read Converted Value
    return ADC1->DR;
}

#endif