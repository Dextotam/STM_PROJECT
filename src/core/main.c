/* DHT22 + SSD1306 + RTC + BH1750 
 * DHT22 DATA -> PA1
 * OLED VCC -> 3.3V
 * OLED GND -> GND
 * OLED SCL -> PB6 
 * OLED SDA -> PB7 
 * DS3231 SCL -> PB6 
 * DS3231 SDA -> PB7 
 * BH1750 SCL -> PB6 
 * BH1750 SDA -> PB7 
 */

#include "main.h"
#include "STM32F407_OLED_SSD1306_Driver.h"
#include "dht22.h"
#include "ds3231.h"
#include "bh1750.h"
#include "dwt_delay.h"
#include <stdio.h>

DHT22_Data dht22_data;
DS3231_Time rtc_time;
char oled_buffer[32];
float light_level = 0.0f;

extern I2C_HandleTypeDef myI2Chandle;

// ============= GPIO Ініціалізація =============

void MX_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    DHT22_SetPinInput();
}

// ============= Системне Тактування =============

void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 8;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 7;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5);
}


int main(void) {
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    DWT_Init();

    for(int i = 0; i < 2; i++) {
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);
        HAL_Delay(100);
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
        HAL_Delay(100);
    }

    OLED_SSD1306_Init();
    HAL_Delay(100);

    BH1750_Init();

    OLED_SSD1306_Fill(OLED_COLOR_BLACK);
    OLED_SSD1306_GotoXY(5, 10);
    OLED_SSD1306_Puts("Weather Station", &OLED_Font_7x10, OLED_COLOR_WHITE);
    OLED_SSD1306_GotoXY(5, 30);
    OLED_SSD1306_Puts("DHT22 + RTC + LUM", &OLED_Font_7x10, OLED_COLOR_WHITE);
    OLED_SSD1306_GotoXY(5, 45);
    OLED_SSD1306_Puts("Initializing..", &OLED_Font_7x10, OLED_COLOR_WHITE);
    OLED_SSD1306_UpdateScreen();

    HAL_Delay(2000);

    // DS3231_SetTime(16, 43, 0);
    // DS3231_SetDate(4, 5, 2, 26);

    while(1) {
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);

        DS3231_ReadTime(&rtc_time);

        uint8_t result = DHT22_ReadData(&dht22_data);

        light_level = BH1750_ReadLight();

        OLED_SSD1306_Fill(OLED_COLOR_BLACK);

        // ═══════ ЧАС  ═══════
        sprintf(oled_buffer, "%02d:%02d:%02d",
                rtc_time.hours, rtc_time.minutes, rtc_time.seconds);
        OLED_SSD1306_GotoXY(5, 5);
        OLED_SSD1306_Puts(oled_buffer, &OLED_Font_7x10, OLED_COLOR_WHITE);

        sprintf(oled_buffer, "%02d.%02d.20%02d",
                rtc_time.date, rtc_time.month, rtc_time.year);
        OLED_SSD1306_GotoXY(5, 15);
        OLED_SSD1306_Puts(oled_buffer, &OLED_Font_7x10, OLED_COLOR_WHITE);

        OLED_SSD1306_DrawLine(0, 25, 127, 25, OLED_COLOR_WHITE);

        if(result && dht22_data.checksum_ok) {
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET); // Зелений

            // ═══════ ТЕМПЕРАТУРА ═══════
            OLED_SSD1306_GotoXY(5, 29);
            OLED_SSD1306_Puts("T:", &OLED_Font_7x10, OLED_COLOR_WHITE);
            sprintf(oled_buffer, "%.1f C", dht22_data.temperature);
            OLED_SSD1306_GotoXY(22, 29);
            OLED_SSD1306_Puts(oled_buffer, &OLED_Font_7x10, OLED_COLOR_WHITE);

            // ═══════ ВОЛОГІСТЬ ═══════
            OLED_SSD1306_GotoXY(5, 40);
            OLED_SSD1306_Puts("H:", &OLED_Font_7x10, OLED_COLOR_WHITE);
            sprintf(oled_buffer, "%.1f%%", dht22_data.humidity);
            OLED_SSD1306_GotoXY(25, 40);
            OLED_SSD1306_Puts(oled_buffer, &OLED_Font_7x10, OLED_COLOR_WHITE);

            if(dht22_data.temperature > 25.0f) {
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
            }
            if(dht22_data.humidity > 60.0f) {
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);
            }

        } else {
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);

            OLED_SSD1306_GotoXY(20, 40);
            OLED_SSD1306_Puts("DHT22", &OLED_Font_7x10, OLED_COLOR_WHITE);
            OLED_SSD1306_GotoXY(20, 52);
            OLED_SSD1306_Puts("ERROR!", &OLED_Font_7x10, OLED_COLOR_WHITE);
        }

        // ═══════ ОСВІТЛЕНІСТЬ  ═══════
        OLED_SSD1306_GotoXY(5, 51);
        OLED_SSD1306_Puts("L:", &OLED_Font_7x10, OLED_COLOR_WHITE);
        if(light_level >= 0) {
            if(light_level < 1000) {
                sprintf(oled_buffer, "%.0f lx", light_level);
            } else {
                sprintf(oled_buffer, "%.0fk lx", light_level / 1000.0f);
            }
        } else {
            sprintf(oled_buffer, "ERR");
        }
        OLED_SSD1306_GotoXY(22, 51);
        OLED_SSD1306_Puts(oled_buffer, &OLED_Font_7x10, OLED_COLOR_WHITE);

        OLED_SSD1306_UpdateScreen();

        HAL_Delay(1000);
    }
}

void Error_Handler(void) {
    __disable_irq();
    while(1) {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
        HAL_Delay(200);
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) {
}
#endif
