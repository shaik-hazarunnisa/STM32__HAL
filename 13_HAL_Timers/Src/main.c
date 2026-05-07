#include <stdio.h>
#include "stm32l4xx_hal.h"
#include "led.h"
#include "ext.h"
#include "tim.h"
#include "UART.h"
#include "string.h"

char message[30] = "A second just Ecalapsed\r\n";

//int CNT2;
int main()
{
    HAL_Init();
	SystemClock_Config();
	usart_init();
    tim_timeabase_init();
    while(1)
    {
        //  CNT2++;
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	  if(htim->Instance == TIM3)
	    {
	        HAL_UART_Transmit(&huart2,
	                          (uint8_t *)message,
	                          strlen(message),
	                          100);
	    }
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}
