#ifndef LCD_H
#define LCD_H

#include <reg51.h> 

// Function prototypes

void lcd_init();
void lcd_cmd(unsigned char cmd);
void lcd_dat(unsigned char dat);
void lcd_clear(void);
void delay_ms(unsigned int);
void lcd_string(char *str);

#endif /* LCD_H */
