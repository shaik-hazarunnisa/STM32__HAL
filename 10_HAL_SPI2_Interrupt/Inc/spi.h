

#ifndef SPI_H_
#define SPI_H_

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_spi.h"

extern SPI_HandleTypeDef hspi1;

void MX_SPI1_Init(void);

#endif /* SPI_H_ */
