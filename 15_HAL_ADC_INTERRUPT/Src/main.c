#include "stm32l4xx_hal.h"

extern uint32_t adc_value;

void adc_interrupt_init(void);

int main(void)
{
    HAL_Init();

    adc_interrupt_init();

    while(1)
    {
        /* adc_value updates automatically */
    }
}
