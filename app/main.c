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
    LEDMatrix_init(SPI1, MOSI_PIN, CS_PIN, SCK_PIN);

    while(1)
    {
        for(uint8_t x = 0; x < 8; x++)
        {
            for(uint8_t y = 0; y < 8; y++)
            {
                LEDMatrix_SetPixel(x, y, 1);
                LEDMatrix_Update();

                Systick_delay(100);
            }
        }

        LEDMatrix_Clear();

        /*
        MAX7219_Write(1, 0x80);
        Systick_delay(1000);
        MAX7219_Write(2, 0x40);
        Systick_delay(1000);
        MAX7219_Write(3, 0x20);
        Systick_delay(1000);
        MAX7219_Write(4, 0x10);
        Systick_delay(1000);
        MAX7219_Write(5, 0x08);
        Systick_delay(1000);
        MAX7219_Write(6, 0x04);
        Systick_delay(1000);
        MAX7219_Write(7, 0x02);
        Systick_delay(1000);
        MAX7219_Write(8, 0x01);
        Systick_delay(1000);
        */
    }

    return 0;
}