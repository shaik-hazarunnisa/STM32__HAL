#include "stm32l4xx_hal.h"
#include <string.h>


DMA_HandleTypeDef hdma_memtomem_dma1_channel1;

void SystemClock_Config(void);
void DMA_Init(void);

uint8_t source_buffer[20] = "DMA MEMORY COPY";
uint8_t destination_buffer[20];

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    DMA_Init();
    HAL_DMA_Start(&hdma_memtomem_dma1_channel1,
                  (uint32_t)source_buffer,
                  (uint32_t)destination_buffer,
                  sizeof(source_buffer));

    // Wait until DMA transfer complete
    HAL_DMA_PollForTransfer(&hdma_memtomem_dma1_channel1,
                            HAL_DMA_FULL_TRANSFER,
                            HAL_MAX_DELAY);

    while (1)
    {
        // destination_buffer now contains copied data
    }
}


void DMA_Init(void)
{
    __HAL_RCC_DMA1_CLK_ENABLE();

    hdma_memtomem_dma1_channel1.Instance = DMA1_Channel1;

    hdma_memtomem_dma1_channel1.Init.Request = DMA_REQUEST_2;
    hdma_memtomem_dma1_channel1.Init.Direction = DMA_MEMORY_TO_MEMORY;
    hdma_memtomem_dma1_channel1.Init.PeriphInc = DMA_PINC_ENABLE;
    hdma_memtomem_dma1_channel1.Init.MemInc = DMA_MINC_ENABLE;
    hdma_memtomem_dma1_channel1.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_memtomem_dma1_channel1.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_memtomem_dma1_channel1.Init.Mode = DMA_NORMAL;
    hdma_memtomem_dma1_channel1.Init.Priority = DMA_PRIORITY_HIGH;

    HAL_DMA_Init(&hdma_memtomem_dma1_channel1);
}


void SysTick_Handler(void)
{
    HAL_IncTick();
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
    RCC_OscInitStruct.MSIState = RCC_MSI_ON;
    RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}
