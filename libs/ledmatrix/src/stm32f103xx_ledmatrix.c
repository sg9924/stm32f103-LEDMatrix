#include "stm32f103xx_ledmatrix.h"
#include "stm32f103xx_max7219.h"
#include "stm32f103xx_systick.h"


static MAX7219_Handle hM;
static uint8_t        fb[MAX_NO_OF_MODULES][8];    //frame buffer
static uint8_t        modules = 1;                 //current no of modules


//Initialize LED Matrix
void LEDMatrix_init(SPI_RegDef* SPI, uint8_t data_pin, uint8_t load_pin, uint8_t clock_pin, uint8_t no_of_modules)
{
    modules = no_of_modules; //no of modules / daisy chain count
    MAX7219_init(&hM, SPI1, data_pin, load_pin, clock_pin, no_of_modules);
}



//Set Brightness
void LEDMatrix_SetBrightness(uint8_t level)
{
    MAX7219_Set_Intensity(level);
}



void LEDMatrix_Clear(void)
{
    MAX7219_Clear();
    for(uint8_t row = 0; row < 8; row++)
    {
        //data sent first ends in the farthest module
        for(int8_t m = modules - 1; m >= 0; m--)
            fb[m][row] = 0x00;
    }
}



void LEDMatrix_Fill(void)
{
    MAX7219_Clear();
    for(uint8_t row = 0; row < 8; row++)
    {
        //data sent first ends in the farthest module
        for(int8_t m = modules - 1; m >= 0; m--)
            fb[m][row] = 0xFF;
    }
}



//Set Pixel in a certain position
//x: column position
//y: row position
void LEDMatrix_SetPixel(uint8_t x, uint8_t y, uint8_t state)
{
    if(state > 1) return;
    if(x > (modules * 7) || y > 7) return;  //invalid coordinates

    //mask for the position of the pixel needed to be set
    //x%8 gives the pixel position in the column
    //x/8 gives the module
    uint8_t mask = 0x80 >> ((7-x)%8);  //from left to right
    //uint8_t mask = 0x80 >> (x%8);    //from right to left

    //x/8: selects the module (0 to max from left to right)
    //ON
    if(state == 1) fb[x/8][y] |= mask;
    //OFF
    else fb[x/8][y] &= ~mask;
}




//Update the Matrix with the frame buffer contents
void LEDMatrix_Update(void)
{
    for(uint8_t row = 0; row < 8; row++)
    {
        //data sent first ends in the farthest module
        for(int8_t m = modules - 1; m >= 0; m--)
            MAX7219_Write(row + 1, fb[m][row]);
        MAX7219_Load();
    }
}