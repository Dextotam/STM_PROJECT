#ifndef DHT22_H
#define DHT22_H

#include "main.h"

#define DHT22_PORT GPIOA
#define DHT22_PIN GPIO_PIN_1

typedef struct {
    float temperature;
    float humidity;
    uint8_t checksum_ok;
    uint8_t raw_data[5];
} DHT22_Data;

void DHT22_SetPinOutput(void);
void DHT22_SetPinInput(void);
uint8_t DHT22_ReadPin(void);
void DHT22_WritePin(uint8_t state);
void DHT22_Start(void);
uint8_t DHT22_CheckResponse(void);
uint8_t DHT22_ReadBit(void);
uint8_t DHT22_ReadByte(void);
uint8_t DHT22_ReadData(DHT22_Data *data);

#endif
