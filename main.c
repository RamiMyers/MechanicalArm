#include "servo.h"
#include "UART.h"
#include "ADC.h"

#define ADC_DEADBAND 10
#define POT_MIN 0
#define POT_MAX 4095

// TODO: Read multiple potentiometers
// TODO: Control 3 servos from different pots

void main(void) {
    UART_Init();
    ServoInit();
    ADC_Init();

    uint32_t last_pot = 0;
    uint32_t pot;

    while (1) {
        pot = ADC_Read();
        if (abs((int)pot - (int)last_pot) > ADC_DEADBAND) {
            ServoSetAngle(map(pot, POT_MIN, POT_MAX, ANGLE_MIN, ANGLE_MAX));
            last_pot = pot;
        }
    }
}