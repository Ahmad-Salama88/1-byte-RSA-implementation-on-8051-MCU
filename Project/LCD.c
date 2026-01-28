#include <reg51.h> 
#include "lcd.h"

/* I commented all lcd functions not to exceede the code size */ 

/*  
// LCD pin definitions
#define LCD_DATA P1
sbit LCD_RS = P2^0;  // Register Select pin
sbit LCD_EN = P2^1;  // Enable pin


// Initialize LCD
void lcd_init() {
    lcd_cmd(0x38);  // 8-bit mode, 2 lines, 5x7 dots
    lcd_cmd(0x0E);  // Display ON, cursor OFF
    lcd_cmd(0x01);  // Clear display
    lcd_cmd(0x06);  // Auto increment cursor
    lcd_cmd(0x80);  // Move cursor to first line
}

// Send command to LCD
void lcd_cmd(unsigned char cmd) {
    LCD_DATA = cmd;  // Send command to LCD data pins
    LCD_RS = 0;  // Set RS to command mode
    LCD_EN = 1;  // Enable LCD
    delay_ms(2);  // Wait for 2ms
    LCD_EN = 0;  // Disable LCD
}

// Send data to LCD
void lcd_dat(unsigned char dat) {
    LCD_DATA = dat;  // Send data to LCD data pins
    LCD_RS = 1;  // Set RS to data mode
    LCD_EN = 1;  // Enable LCD
    delay_ms(2);  // Wait for 2ms
    LCD_EN = 0;  // Disable LCD
}

void lcd_clear(void)
{
	lcd_cmd(0x01);
}


// Display a string on LCD
void lcd_string(char *str)
{
	lcd_clear(); 
    while (*str != '\0')
    {
        lcd_dat(*str);   // Send each character
        str++;           // Move to next character
    }
}

*/

// Delay function in milliseconds
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 127; j++);
}






