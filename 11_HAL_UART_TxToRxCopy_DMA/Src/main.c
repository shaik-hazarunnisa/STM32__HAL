#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_uart.h"
#include "stm32l4xx_hal_dma.h"

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_tx;
DMA_HandleTypeDef hdma_usart2_rx;

void SystemClock_Config(void);
void USART2_UART_Init(void);
void DMA_Init(void);

uint8_t tx_buffer[] = "Hello DMA UART\r\n";
uint8_t rx_buffer[50];

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    DMA_Init();
    USART2_UART_Init();

   __HAL_LINKDMA(&huart2, hdmatx, hdma_usart2_tx);
   __HAL_LINKDMA(&huart2, hdmarx, hdma_usart2_rx);

    // Start UART DMA Receive
    HAL_UART_Receive_DMA(&huart2, rx_buffer, sizeof(rx_buffer));

    while(1)
    {
        HAL_UART_Transmit_DMA(&huart2, tx_buffer, strlen((char*)tx_buffer));
        HAL_Delay(1000);
    }
}

void USART2_UART_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

 //   __HAL_RCC_GPIOA_CLK_ENABLE();
  //  __HAL_RCC_USART2_CLK_ENABLE();

    // USART2 GPIO Configuration
    // PA2 -> TX
    // PA3 -> RX

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    __HAL_LINKDMA(&huart2, hdmatx, hdma_usart2_tx);
    __HAL_LINKDMA(&huart2, hdmarx, hdma_usart2_rx);

}

void DMA_Init(void)
{
    __HAL_RCC_DMA1_CLK_ENABLE();

    // USART2 TX DMA
    hdma_usart2_tx.Instance = DMA1_Channel7;
    hdma_usart2_tx.Init.Request = DMA_REQUEST_2;
    hdma_usart2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_tx.Init.Mode = DMA_NORMAL;
    hdma_usart2_tx.Init.Priority = DMA_PRIORITY_LOW;

    HAL_DMA_Init(&hdma_usart2_tx);

      // USART2 RX DMA
      hdma_usart2_rx.Instance = DMA1_Channel6;
      hdma_usart2_rx.Init.Request = DMA_REQUEST_2;
      hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
      hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
      hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
      hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
      hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
      hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;
      hdma_usart2_rx.Init.Priority = DMA_PRIORITY_HIGH;

      HAL_DMA_Init(&hdma_usart2_rx);

         // DMA Interrupt Enable
         HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
         HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);

         HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
         HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);
}

void DMA1_Channel6_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_usart2_rx);
}

void DMA1_Channel7_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_usart2_tx);
}

void USART2_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart2);
}

void SysTick_Handler(void)
{
	 HAL_IncTick();
	}

	void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
	{
	    if (huart->Instance == USART2)
	    {
	        // Echo received data back
	        HAL_UART_Transmit_DMA(&huart2, rx_buffer, sizeof(rx_buffer));
	    }
	}

void SystemClock_Config(void)
{
	 RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

	    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
	    RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	    RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
	    RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
	    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

	    HAL_RCC_OscConfig(&RCC_OscInitStruct);

	    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK |
	                                  RCC_CLOCKTYPE_HCLK |
									  RCC_CLOCKTYPE_PCLK1 |
									  RCC_CLOCKTYPE_PCLK1 |
									  RCC_CLOCKTYPE_PCLK2;

		RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
		RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

		HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
 }
