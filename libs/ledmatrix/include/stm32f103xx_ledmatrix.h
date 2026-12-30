#ifndef __STM32F103XX_LEDMATRIX_MAX7219_H__
#define __STM32F103XX_LEDMATRIX_MAX7219_H__

#include <stdint.h>
#include "stm32f103xx_spi.h"

#define MAX_NO_OF_MODULES                     4


void LEDMatrix_init(SPI_RegDef* SPI, uint8_t data_pin, uint8_t load_pin, uint8_t clock_pin);
void LEDMatrix_SetBrightness(uint8_t level);
void LEDMatrix_Clear(void);
void LEDMatrix_Fill(void);
void LEDMatrix_SetPixel(uint8_t x, uint8_t y, uint8_t state);
void LEDMatrix_Update(void);




#endif