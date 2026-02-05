#include "bh1750.h"

extern I2C_HandleTypeDef myI2Chandle;

void BH1750_Init(void) {
    uint8_t cmd = BH1750_POWER_ON;
    HAL_I2C_Master_Transmit(&myI2Chandle, BH1750_I2C_ADDRESS, &cmd, 1, 100);
    HAL_Delay(10);

    cmd = BH1750_CONT_H_RES;  // Continuous mode, 1 lx resolution
    HAL_I2C_Master_Transmit(&myI2Chandle, BH1750_I2C_ADDRESS, &cmd, 1, 100);
    HAL_Delay(180);
}

float BH1750_ReadLight(void) {
    uint8_t data[2];

    if(HAL_I2C_Master_Receive(&myI2Chandle, BH1750_I2C_ADDRESS, data, 2, 100) == HAL_OK) {
        // Об'єднуємо 2 байти в 16-біт число
        uint16_t raw = (data[0] << 8) | data[1];
        //  lux = raw / 1.2
        return (float)raw / 1.2f;
    }

    return -1.0f;
}
