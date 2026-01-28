#ifndef UART_H
#define UART_H

#include <reg51.h>
#include "config.h"   // Global configuration (F_CPU, BAUDRATE, types)


/* ------------------- Basic functions ------------------ */


void uart_init(void);           // Initialize UART
void uart_send(char c);    // Send single character
char uart_receive(void);   // Receive single character
void uart_send_string(char *str);




/* ------------------- Added functions for 8-bit from user and 16-bit from MCU ------------------ */


/* Receive an 8-bit number represented in 3 ascii characters (in range 255)  
And Convert it into 8-bit number. (MSB comes first) -- [Receive & convert]*/ 
uint16_t uart_receive_3digit_asciiToDecimal(void);	// receive until (Enter) or all 3 digits 


uint32_t uart_receive_5digit_asciiToDecimal(void); 	// receive 5-digit number and convert it to decimal 
													// receive until (Enter) or all 5 digits


/* Send a 16-bit number as 5 decimal characters (in ascii format), (Send MSB first)	-- [Convert & send]  */ 
void uart_send_2Byte_DecimalToAscii(uint16_t num);




#endif /* UART_H */
