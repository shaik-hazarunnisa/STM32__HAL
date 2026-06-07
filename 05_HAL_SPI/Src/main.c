//#include "stm32l4xx_hal.h"
#include "spi.h"
#include <string.h>
#include <stdio.h>

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
void usart_init(void);

#define FLASH_CS_LOW()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define FLASH_CS_HIGH() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)

#define CMD_WRITE_ENABLE     0x06
#define CMD_READ_STATUS      0x05
#define CMD_PAGE_PROGRAM     0x02
#define CMD_READ_DATA        0x03
#define CMD_SECTOR_ERASE     0x20
#define CMD_READ_ID          0x9F


UART_HandleTypeDef huart2;

void usart_init(void);
void SystemClock_Config(void);

uint8_t tx_buffer[256];
uint8_t rx_buffer[256];
char msg[100];

void Flash_WriteEnable(void)
{
    uint8_t cmd = CMD_WRITE_ENABLE;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    FLASH_CS_HIGH();
}

uint8_t Flash_ReadStatus(void)
{
    uint8_t cmd = CMD_READ_STATUS;
    uint8_t status;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    HAL_SPI_Receive(&hspi1, &status, 1, 100);
    FLASH_CS_HIGH();

    return status;
}

void Flash_WaitBusy(void)
{
    while(Flash_ReadStatus() & 0x01);
}

void Flash_ReadID(void)
{
    uint8_t cmd = CMD_READ_ID;
    uint8_t id[3];

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    HAL_SPI_Receive(&hspi1, id, 3, 100);
    FLASH_CS_HIGH();

    sprintf(msg, "Flash ID: %02X %02X %02X\r\n", id[0], id[1], id[2]);
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
}

void Flash_WriteData(uint32_t address, uint8_t *data, uint16_t size)
{
    uint8_t cmd[4];

    Flash_WriteEnable();

    cmd[0] = CMD_PAGE_PROGRAM;
    cmd[1] = (address >> 16) & 0xFF;
    cmd[2] = (address >> 8) & 0xFF;
    cmd[3] = address & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi1, cmd, 4, 100);
    HAL_SPI_Transmit(&hspi1, data, size, 100);
    FLASH_CS_HIGH();

    Flash_WaitBusy();
}

void Flash_ReadData(uint32_t address, uint8_t *buffer, uint16_t size)
{
    uint8_t cmd[4];

    cmd[0] = CMD_READ_DATA;
    cmd[1] = (address >> 16) & 0xFF;
    cmd[2] = (address >> 8) & 0xFF;
    cmd[3] = address & 0xFF;

    FLASH_CS_LOW();
    HAL_SPI_Transmit(&hspi1, cmd, 4, 100);
    HAL_SPI_Receive(&hspi1, buffer, size, 100);
    FLASH_CS_HIGH();
}

int main()
{
	 HAL_Init();
	    SystemClock_Config();
	    MX_SPI1_Init();
	    usart_init();

	    char test_data[] = "STM32 SPI FLASH TEST";

	    HAL_Delay(100);
	    while(1)
	   	   	       {
	    Flash_ReadID();

	    Flash_WriteData(0x000000, (uint8_t*)test_data, strlen(test_data));

	    memset(rx_buffer, 0, sizeof(rx_buffer));

	    Flash_ReadData(0x000000, rx_buffer, strlen(test_data));
	    sprintf(msg, "Read Data: %s\r\n", rx_buffer);
	       HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);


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

void SysTick_Handler(void)
{
	HAL_IncTick();
	//HAL_SYSTICK_IRQHandler();
}
