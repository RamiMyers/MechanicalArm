#include "servo.h"
#include "UART.h"
#include "ADC.h"

#define POT_MIN 0
#define POT_MAX 4095

// TODO: Fix potentiometers having slight impact on other servos

void main(void) {
    UART_Init();
    ServoInit();
    ADC_Init();

    uint32_t pot0, pot1;

    while (1) {
        pot0 = ADC_Read(0);
        pot1 = ADC_Read(1);
        ServoSetAngle(0, map(pot0, POT_MIN, POT_MAX, ANGLE_MIN, ANGLE_MAX));
        ServoSetAngle(1, map(pot1, POT_MIN, POT_MAX, ANGLE_MIN, ANGLE_MAX));
    }
}