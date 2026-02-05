#ifndef DS3231_H
#define DS3231_H

#include "main.h"

#define DS3231_I2C_ADDRESS 0xD0

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;
} DS3231_Time;

uint8_t BCD2DEC(uint8_t bcd);
uint8_t DEC2BCD(uint8_t dec);

void DS3231_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds);
void DS3231_SetDate(uint8_t day, uint8_t date, uint8_t month, uint8_t year);
void DS3231_ReadTime(DS3231_Time *time);
float DS3231_GetTemperature(void);

#endif // DS3231_H
