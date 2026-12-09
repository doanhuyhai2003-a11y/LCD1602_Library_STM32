#include <stdint.h>

#include "lcd.h"

/*
*@param data: 8bit data D0 - D7
*
*
*/

void LCD_Write_Byte(LCD_Handler* mLCD, uint8_t data, uint8_t mode)
{
    if (mode == CMD) 
    {
        HAL_GPIO_Write(mLCD->PORT_CON, mLCD->LCD_RS, RESET);
    }

    else if (mode == DATA)
    {
        HAL_GPIO_Write(mLCD->PORT_CON, mLCD->LCD_RS, SET);
    }

    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D0, (data & 0x01) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D1, (data & 0x02) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D2, (data & 0x04) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D3, (data & 0x08) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D4, (data & 0x10) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D5, (data & 0x20) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D6, (data & 0x40) ? 1 : 0 );
    HAL_GPIO_Write(mLCD->PORT_DATA, mLCD->LCD_D7, (data & 0x80) ? 1 : 0 );
    
    HAL_GPIO_Write(mLCD->PORT_CON, mLCD->LCD_E, SET);
    HAL_Delay(1);
}

/*
*char data[3] = "Hi"
*LCD_Write_Data(data)
    //ptr = &data => *ptr = 'H'
    LCD_Write_Byte(uint8_t data) 
        //need a 8bit data =>  H => 0x48h;  
*/
void LCD_Write_Data(LCD_Handler* mLCD, char * ptr)
{
    while (*ptr)
    {
        LCD_Write_Byte(mLCD, *(ptr++), DATA); //we only have a pointer mLCD, 
                                               //this function needs a mLCD in order to pass address to pointer in rooted function
                                               //so basically we have *mLCD point to a mLCD variable
                                               //then we have 
    }
}

/*
*LCD_Write_Cmd(0x20, CMD)
*
*/
void LCD_Write_Cmd(LCD_Handler* mLCD, uint8_t cmd)
{
    LCD_Write_Byte(mLCD, cmd, CMD);   
}

/*
*LCD_Init()
*/
void LCD_Init(LCD_Handler* myLCD)
{
    HAL_GPIO_Write(myLCD->PORT_CON, myLCD->LCD_RW, RESET);
    HAL_Delay(50);
    LCD_Write_Cmd(0x38); //set 8 bit 2 lines
    HAL_Delay(5);
    LCD_Write_Cmd(0x0C); //reset without cursor
    HAL_Delay(5);
    LCD_Write_Cmd(0x01); //Clear screen
    HAL_Delay(5);
    LCD_Write_Cmd(0x06); //set direction
}