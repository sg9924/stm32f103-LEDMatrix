#ifndef __STM32F103XX_LEDMATRIX_MAX7219_H__
#define __STM32F103XX_LEDMATRIX_MAX7219_H__

#include <stdint.h>
#include "stm32f103xx_spi.h"

#define MAX_NO_OF_MODULES                     4

typedef enum {ROT_0, ROT_90, ROT_180, ROT_270} matrix_rot;   //rotation in clockwise direction
typedef struct
{
    uint8_t grid_x, grid_y; //position of each module
    matrix_rot rot;         //orientation of each module
    uint8_t reverse;        //reverse the column positions: 0/1
}Matrix_Module_t;


void LEDMatrix_SetLayout(uint8_t cols, uint8_t rows);
void LEDMatrix_ConfigModule(uint8_t index, Matrix_Module_t m);
uint8_t LEDMatrix_GetGridRows();
uint8_t LEDMatrix_GetGridCols();
void LEDMatrix_init(SPI_RegDef* SPI, uint8_t data_pin, uint8_t load_pin, uint8_t clock_pin, uint8_t no_of_modules);
void LEDMatrix_SetBrightness(uint8_t level);
void LEDMatrix_Clear(void);
void LEDMatrix_Fill(void);
void LEDMatrix_SetPixel(uint8_t x, uint8_t y, uint8_t state);
void LEDMatrix_Update(void);



#endif