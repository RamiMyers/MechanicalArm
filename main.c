#include "servo.h"
#include "UART.h"
#include "ADC.h"
#include "I2C.h"
#include "PCA9685.h"

#define ADC_DEADBAND 10

// TODO: Connect pot to 5V on STM32
// TODO: Translate pot ADC to PWM on servo driver

int main(void) {
    UART_Init();
    printf("UART init\r\n");
    I2C1_Init();
    printf("I2C1 init\r\n");
    ADC_Init();
    printf("ADC init\r\n");

    uint32_t last_pot = 0;
    uint32_t pot;

    char mode1 = 0x11;
    char prescaleValue = 121;
    char pwm[4] = {0x00, 0x00, 0x33, 0x01};

    printf("Starting Write Sequence\r\n");
    // SLEEP & ALL_CALL enabled
    I2C1_Burst_Write(SADDR, MODE1, 1, &mode1);
    printf("Wakeup Sequence Successful\r\n");
    I2C1_Burst_Write(SADDR, PRE_SCALE, 1, &prescaleValue);
    printf("Prescaler Set\r\n");
    // AUTO_INCREMENT & ALL_CALL enabled
    mode1 = 0x21;
    I2C1_Burst_Write(SADDR, MODE1, 1, &mode1);
    printf("Write Successful\r\n");
    I2C1_Burst_Write(SADDR, LED0_ON_L, 4, pwm);
    printf("Wrote to LED\r\n");
    while (1) {
        pot = ADC_Read();
        if (abs(pot - last_pot) > ADC_DEADBAND) {
            printf("%d\r\n", pot);
            ServoSetAngle(map(last_pot, 0, 4095, 0, 180));
            last_pot = pot;
        }
    }
    return 0;
}