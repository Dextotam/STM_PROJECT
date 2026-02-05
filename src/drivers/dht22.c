#include "dht22.h"
#include "dwt_delay.h"

void DHT22_SetPinOutput(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT22_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT22_PORT, &GPIO_InitStruct);
}

void DHT22_SetPinInput(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT22_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT22_PORT, &GPIO_InitStruct);
}

uint8_t DHT22_ReadPin(void) {
    return HAL_GPIO_ReadPin(DHT22_PORT, DHT22_PIN);
}

void DHT22_WritePin(uint8_t state) {
    HAL_GPIO_WritePin(DHT22_PORT, DHT22_PIN, state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void DHT22_Start(void) {
    DHT22_SetPinOutput();
    DHT22_WritePin(0);
    HAL_Delay(2);
    DHT22_WritePin(1);
    delay_us(30);
    DHT22_SetPinInput();
}

uint8_t DHT22_CheckResponse(void) {
    uint32_t timeout;

    timeout = 0;
    while(DHT22_ReadPin()) {
        delay_us(2);
        timeout++;
        if(timeout > 50) return 0;
    }

    timeout = 0;
    while(!DHT22_ReadPin()) {
        delay_us(2);
        timeout++;
        if(timeout > 50) return 0;
    }

    timeout = 0;
    while(DHT22_ReadPin()) {
        delay_us(2);
        timeout++;
        if(timeout > 50) return 0;
    }

    return 1;
}

uint8_t DHT22_ReadBit(void) {
    uint32_t timeout = 0;

    while(!DHT22_ReadPin()) {
        delay_us(1);
        timeout++;
        if(timeout > 100) return 0;
    }

    delay_us(30);
    uint8_t bit = DHT22_ReadPin();

    timeout = 0;
    while(DHT22_ReadPin()) {
        delay_us(1);
        timeout++;
        if(timeout > 100) break;
    }

    return bit;
}

uint8_t DHT22_ReadByte(void) {
    uint8_t byte = 0;
    for(uint8_t i = 0; i < 8; i++) {
        byte <<= 1;
        byte |= DHT22_ReadBit();
    }
    return byte;
}

uint8_t DHT22_ReadData(DHT22_Data *data) {
    uint8_t buffer[5] = {0};

    DHT22_Start();

    if(!DHT22_CheckResponse()) {
        data->checksum_ok = 0;
        return 0;
    }

    for(uint8_t i = 0; i < 5; i++) {
        buffer[i] = DHT22_ReadByte();
        data->raw_data[i] = buffer[i];
    }

    uint8_t checksum = buffer[0] + buffer[1] + buffer[2] + buffer[3];

    if(checksum != buffer[4]) {
        data->checksum_ok = 0;
    } else {
        data->checksum_ok = 1;
    }

    uint16_t humidity_raw = ((uint16_t)buffer[0] << 8) | buffer[1];
    data->humidity = (float)humidity_raw / 10.0f;

    uint16_t temperature_raw = (((uint16_t)buffer[2] & 0x7F) << 8) | buffer[3];
    data->temperature = (float)temperature_raw / 10.0f;

    if(buffer[2] & 0x80) {
        data->temperature = -data->temperature;
    }

    if(data->humidity < 0.0f || data->humidity > 100.0f) {
        return 0;
    }

    if(data->temperature < -40.0f || data->temperature > 80.0f) {
        return 0;
    }

    return data->checksum_ok;
}
