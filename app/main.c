#include "stm32f103xx_init.h"
#include "stm32f103xx_systick.h"
#include "stm32f103xx_spi.h"
#include "stm32f103xx_ledmatrix.h"
#include "stm32f103xx_max7219.h"
#include "log.h"

#define CS_PIN        GPIO_PIN4
#define SCK_PIN       GPIO_PIN5
#define MOSI_PIN      GPIO_PIN7

int main()
{
    board_init();
    LEDMatrix_init(SPI1, MOSI_PIN, CS_PIN, SCK_PIN, 2);
    LEDMatrix_SetLayout(1, 2);
    LEDMatrix_ConfigModule(0, (Matrix_Module_t){0, 0, ROT_0, 0});  //module 1
    LEDMatrix_ConfigModule(1, (Matrix_Module_t){0, 1, ROT_180, 0});  //module 2

    while(1)
    {
        //Animation 1
        for(uint8_t x = 0; x < (8 * LEDMatrix_GetGridCols()); x++)
        {
            for(uint8_t y = 0; y < (8 * LEDMatrix_GetGridRows()); y++)
            {
                LEDMatrix_SetPixel(x, y, 1); //switch on pixels
                LEDMatrix_Update();
                Systick_delay(100);
            }
        }
        LEDMatrix_Clear();  //updates in buffer
        LEDMatrix_Update(); //buffer is loaded into the display
        Systick_delay(1000);

        //Animation 2
        LEDMatrix_Fill();
        LEDMatrix_Update();
        Systick_delay(1000);
        for(uint8_t x = 0; x < (8 * LEDMatrix_GetGridCols()); x++)
        {
            for(uint8_t y = 0; y < (8 * LEDMatrix_GetGridRows()); y++)
            {
                LEDMatrix_SetPixel(x, y, 0); //switch off pixels
                LEDMatrix_Update();
                Systick_delay(100);
            }
        }
    }

    return 0;
}