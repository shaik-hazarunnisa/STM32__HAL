#include"stm32l4xx_hal.h"
#include"tim.h"

TIM_HandleTypeDef  TimHandle;

void tim_timeabase_init(void)
{
	//TIM_HandleTypeDef TimHandle;
	__HAL_RCC_TIM3_CLK_ENABLE();

	TimHandle.Instance = TIM3;
	TimHandle.Init.Prescaler = 4000 - 1;
	TimHandle.Init.Period = 1000 - 1;
	TimHandle.Init.ClockDivision = 0;
	TimHandle.Init.CounterMode = TIM_COUNTERMODE_UP;
	HAL_TIM_Base_Init(&TimHandle);
	HAL_NVIC_SetPriority(TIMx_IRQn , 0, 0);
    HAL_NVIC_EnableIRQ(TIMx_IRQn );

    HAL_TIM_Base_Start_IT(&TimHandle);
}


void TIM3_IRQHandler(void)
{
	HAL_TIM_IRQHandler(&TimHandle);
}
