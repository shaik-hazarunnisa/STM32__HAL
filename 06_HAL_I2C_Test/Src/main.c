#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_i2c.h"
#include "I2C.h"
#include <string.h>
#include <stdio.h>

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
void usart_init(void);
//static void MX_GPIO_Init(void);
//static void MX_I2C1_Init(void);

#define BME280_ADDR        (0x77 << 1)
#define BME280_CHIP_ID     0xD0
#define BME280_CTRL_HUM    0xF2
#define BME280_STATUS      0xF3
#define BME280_CTRL_MEAS   0xF4
#define BME280_CONFIG      0xF5
#define BME280_PRESS_MSB   0xF7

uint8_t chip_id;
uint8_t data[8];
char buffer1[30];
char buffer2[30];
char buffer3[30];
int32_t raw_pressure;
int32_t raw_temperature;
int32_t raw_humidity;

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_I2C1_Init();
    usart_init();

    HAL_Delay(100);
    char msg[] = "System Started...\r\n";
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
/*
  uint16_t dig_T1;
    int16_t  dig_T2, dig_T3;

    int32_t var1, var2, T;*/

    HAL_I2C_Mem_Read(&hi2c1,
                      BME280_ADDR,
                      BME280_CHIP_ID,
                      I2C_MEMADD_SIZE_8BIT,
                      &chip_id,
                      1,
                      HAL_MAX_DELAY);

    if(chip_id == 0x60)
    {
        uint8_t ctrl_hum = 0x01;
        uint8_t ctrl_meas = 0x27;
        uint8_t config = 0xA0;

        HAL_I2C_Mem_Write(&hi2c1,
                           BME280_ADDR,
                           BME280_CTRL_HUM,
                           I2C_MEMADD_SIZE_8BIT,
                           &ctrl_hum,
                           1,
                           HAL_MAX_DELAY);

        HAL_I2C_Mem_Write(&hi2c1,
                           BME280_ADDR,
                           BME280_CTRL_MEAS,
                           I2C_MEMADD_SIZE_8BIT,
                           &ctrl_meas,
                           1,
                           HAL_MAX_DELAY);
    }


    while(1)
    {
        // Read 8 bytes starting from Pressure MSB
        if(HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, BME280_PRESS_MSB, I2C_MEMADD_SIZE_8BIT, data, 8, 100) == HAL_OK)
        {
            raw_pressure = ((uint32_t)data[0] << 12) | ((uint32_t)data[1] << 4) | ((uint32_t)data[2] >> 4);
            raw_temperature = ((uint32_t)data[3] << 12) | ((uint32_t)data[4] << 4) | ((uint32_t)data[5] >> 4);
            raw_humidity = ((uint32_t)data[6] << 8) | (uint32_t)data[7];
            int temp_estimate = raw_temperature / 20000.0;
          /*  var1 = ((((raw_temperature >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
            var2 = (((((raw_temperature >> 4) - ((int32_t)dig_T1)) * ((raw_temperature >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
            int32_t t_fine = var1 + var2;
            T = (t_fine * 5 + 128) >> 8; // T is now temperature in Celsius * 100*/

            // Combined string with newlines for scannability
             snprintf(msg, sizeof(msg), "Temp = %d C\r\n", temp_estimate);
            HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
        }
        else
        {
            char error[] = "I2C Error!\r\n";
            HAL_UART_Transmit(&huart2, (uint8_t*)error, strlen(error), 100);
        }
        HAL_Delay(1000);
    }

  }

void usart_init(void)
{
	//UART_HandleTypeDef huart2;
	GPIO_InitTypeDef  GPIO_InitStruct = {0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_USART2_CLK_ENABLE();

	GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	huart2.Instance = USART2;
	huart2.Init.BaudRate = 115200;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;

	HAL_UART_Init(&huart2);
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
    RCC_OscInitStruct.MSIState = RCC_MSI_ON;
    RCC_OscInitStruct.MSICalibrationValue = 0;
    RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_8;   // 4 MHz
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}

void SysTick_Handler(void) {
	HAL_IncTick();
}
