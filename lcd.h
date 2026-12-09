#ifndef LCD_H
#define LCD_H
#include <stdint.h>
#define CMD     0x00
#define DATA    0x01

/*
LCD.PORT = GPIOx
LCD.D0 = GPIO_Pin_x

*/

typedef struct
{
    /* data */
    GPIO_TypeDef* PORT_DATA;
    GPIO_TypeDef* PORT_CON;
    uint16_t LCD_D0;
    uint16_t LCD_D1;
    uint16_t LCD_D2;
    uint16_t LCD_D3;
    uint16_t LCD_D4;
    uint16_t LCD_D5;
    uint16_t LCD_D6;
    uint16_t LCD_D7;
    uint16_t LCD_RS;
    uint16_t LCD_RW;
    uint16_t LCD_E;
} LCD_Handler;

//LCD_Handler mLCD;

void LCD_init();

void LCD_Write_Data();

#endif
