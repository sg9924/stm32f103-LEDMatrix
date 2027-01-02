#include "stm32f103xx_ledmatrix.h"
#include "stm32f103xx_max7219.h"
#include "stm32f103xx_systick.h"


static MAX7219_Handle  hM;
static uint8_t         fb[MAX_NO_OF_MODULES * 8];       //frame buffer - 1D array
static uint8_t         modules = 1;                     //current no of modules
static Matrix_Module_t cfg[MAX_NO_OF_MODULES];          //configuration for each module
static uint8_t         grid_cols, grid_rows;            //total rows and columns for the connected modules





//Set Module Layout
void LEDMatrix_SetLayout(uint8_t cols, uint8_t rows)   //cols * rows == modules
{
    grid_cols = cols;
    grid_rows = rows;
}


//Configure each Module using a index
void LEDMatrix_ConfigModule(uint8_t index, Matrix_Module_t m)
{
    if (index < modules) cfg[index] = m;
}



uint8_t LEDMatrix_GetGridRows()
{
    return grid_rows;
}



uint8_t LEDMatrix_GetGridCols()
{
    return grid_cols;
}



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
    for(uint8_t i = 0; i < (8*modules); i++)
    {
        fb[i] = 0x00;
    }
}



void LEDMatrix_Fill(void)
{
    MAX7219_Clear();
    for(uint8_t i = 0; i < (8*modules); i++)
    {
        fb[i] = 0xFF;
    }
}



//Set a Pixel in the frame buffer
//x: column position
//y: row position
void LEDMatrix_SetPixel(int8_t x, int8_t y, uint8_t state)
{
    if(state > 1) return;
    if(x >= (grid_cols * 8) || y >= (grid_rows * 8)) return;  //invalid coordinates
    if(x < 0 || y < 0) return;                              //negative corrdinates

    uint16_t fb_index   = y * grid_cols + x/8;
    uint8_t  pixel_mask = 0x80 >> (7- (x % 8));   //from left to right
    //uint8_t  pixel_mask = 0x80 >> (x % 8);      //from right to left

    if(state) fb[fb_index] |= pixel_mask;
    else      fb[fb_index] &= ~pixel_mask;
}




//Update the Matrix with the frame buffer contents
void LEDMatrix_Update(void)
{
    for (uint8_t row = 0; row < 8; row++)
    {
        for (int8_t m = modules - 1; m >= 0; m--)
        {
            uint8_t data = 0;

            for (uint8_t col = 0; col < 8; col++)
            {
                uint8_t c = cfg[m].reverse ? 7 - col : col;
                uint8_t x, y;   //position as per the viewer

                switch (cfg[m].rot)
                {
                    case ROT_90:  x = 7 - row; y = c;       break;
                    case ROT_180: x = 7 - c;   y = 7 - row; break;
                    case ROT_270: x = row;     y = 7 - c;   break;
                    default:      x = c;       y = row;     break;
                }

                uint16_t row_value = cfg[m].grid_y * 8 + y;
                if (fb[row_value * grid_cols + cfg[m].grid_x] & (0x80 >> x))
                    data |= 0x80 >> col;
            }
            MAX7219_Write(row + 1, data);
        }
        MAX7219_Load();
    }
}