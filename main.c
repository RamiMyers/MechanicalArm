#include "servo.h"
#include "UART.h"
#include "ADC.h"

#define ADC_DEADBAND 10

int main(void) {
    UART_Init();
    ServoInit();
    ADC_Init();

    uint32_t last_pot = 0;
    uint32_t pot;

    while (1) {
        pot = ADC_Read();
        printf("Pot: %d\r\n", pot);
        if (abs(pot - last_pot) > ADC_DEADBAND) {
            ServoSetAngle(map(pot, POT_MIN, POT_MAX, ANGLE_MIN, ANGLE_MAX));
            last_pot = pot;
        }
    }
    return 0;
}