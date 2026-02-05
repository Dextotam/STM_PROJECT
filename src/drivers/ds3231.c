#include "ds3231.h"

extern I2C_HandleTypeDef myI2Chandle;

uint8_t BCD2DEC(uint8_t bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

uint8_t DEC2BCD(uint8_t dec) {
    return ((dec / 10) << 4) | (dec % 10);
}

void DS3231_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {
    uint8_t data[4];
    data[0] = 0x00;
    data[1] = DEC2BCD(seconds);
    data[2] = DEC2BCD(minutes);
    data[3] = DEC2BCD(hours);

    HAL_I2C_Master_Transmit(&myI2Chandle, DS3231_I2C_ADDRESS, data, 4, 100);
}

void DS3231_SetDate(uint8_t day, uint8_t date, uint8_t month, uint8_t year) {
    uint8_t data[5];
    data[0] = 0x03;
    data[1] = DEC2BCD(day);
    data[2] = DEC2BCD(date);
    data[3] = DEC2BCD(month);
    data[4] = DEC2BCD(year);

    HAL_I2C_Master_Transmit(&myI2Chandle, DS3231_I2C_ADDRESS, data, 5, 100);
}

void DS3231_ReadTime(DS3231_Time *time) {
    uint8_t data[7];
    uint8_t reg_addr = 0x00;

    HAL_I2C_Master_Transmit(&myI2Chandle, DS3231_I2C_ADDRESS, &reg_addr, 1, 100);

    //  7 байтів (секунди, хвилини, години, день, дата, місяць, рік)
    HAL_I2C_Master_Receive(&myI2Chandle, DS3231_I2C_ADDRESS, data, 7, 100);

    time->seconds = BCD2DEC(data[0] & 0x7F);
    time->minutes = BCD2DEC(data[1] & 0x7F);
    time->hours = BCD2DEC(data[2] & 0x3F);
    time->day = BCD2DEC(data[3] & 0x07);
    time->date = BCD2DEC(data[4] & 0x3F);
    time->month = BCD2DEC(data[5] & 0x1F);
    time->year = BCD2DEC(data[6]);
}

float DS3231_GetTemperature(void) {
    uint8_t data[2];
    uint8_t reg_addr = 0x11;

    HAL_I2C_Master_Transmit(&myI2Chandle, DS3231_I2C_ADDRESS, &reg_addr, 1, 100);
    HAL_I2C_Master_Receive(&myI2Chandle, DS3231_I2C_ADDRESS, data, 2, 100);

    int16_t temp = (data[0] << 8) | data[1];
    return (float)temp / 256.0f;
}
