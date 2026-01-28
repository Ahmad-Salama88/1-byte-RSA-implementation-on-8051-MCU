#include "uart.h"

#define TH1_VALUE (256 - (F_CPU / 12 / 32 / BAUD_RATE))  // Timer 1 reload value

// Initialize UART
void uart_init(void) {
    SCON = 0x50;  // UART mode 1, 8-bit data, REN enabled
    TMOD |= 0x20; // Timer 1, mode 2 (8-bit auto-reload)
    TH1 = TH1_VALUE;
    TL1 = TH1_VALUE;
    TR1 = 1;      // Start Timer 1
}

// Send a single ascii byte
void uart_send(char c)
{
    SBUF = c;
    while (TI == 0);  // Wait until transmission complete
    TI = 0;           // Clear TI flag
}

// recieve a signle ascii byte
char uart_receive(void)
{
    while (RI == 0);  // Wait until a byte is received
    RI = 0;           // Clear RI flag
    return SBUF;      // Return received byte
}


// Send a string over UART
void uart_send_string(char *str)
{
    while (*str != '\0')
    {
        uart_send(*str);  // Send one character
        str++;                 // Next character
    }
}



/* ------------------- Added functions for 8-bit from user and 16-bit from MCU ------------------ */

/* Receive an 8-bit number represented in 3 ascii characters (in range 255)  
   And Convert it into 8-bit number. (MSB comes first)
				[Receive & Convert]  */ 

/* Important error:  for 3-decimal input, it's in range of 0 to 999 -> so, I need 2 bytes to manipulate that not just 1 byte
   what if the user enters more than 256? I have to deal with that. */ 		
uint16_t uart_receive_3digit_asciiToDecimal(void)
{
    uint16_t num = 0;
    uint8_t ch;
    uint8_t count = 0;

    while (count < 3)
    {
        ch = uart_receive();

        if (ch == '\r' || ch == '\n')   // ENTER
            break;
		
		uart_send(ch); 	// display it back on serial 

        if (ch >= '0' && ch <= '9')
        {
            num = (num * 10) + (ch - '0');
            count++;
        }
    }

    return num;   // 0 → 999
}


/* used in decryption: input in range 65536, but 4 bytes for validation*/ 
uint32_t uart_receive_5digit_asciiToDecimal(void)
{
    uint32_t num = 0;
    uint8_t ch;
    uint8_t count = 0;

    while (count < 5)
    {
        ch = uart_receive();

        if (ch == '\r' || ch == '\n')   // ENTER
            break;

		uart_send(ch); 
		
        if (ch >= '0' && ch <= '9')
        {
            num = (num * 10) + (ch - '0');
            count++;
        }
    }

    return num;   // 0 → 99999
}


/* Send a 16-bit number as 5 decimal characters (in ascii format), (Send MSB first)
				[Convert & send]  	*/ 
void uart_send_2Byte_DecimalToAscii(uint16_t num)
{
    if (num >= 10000)
        uart_send((num / 10000) + '0');

    if (num >= 1000)
        uart_send((num / 1000 % 10) + '0');

    if (num >= 100)
        uart_send((num / 100 % 10) + '0');

    if (num >= 10)
        uart_send((num / 10 % 10) + '0');

    uart_send((num % 10) + '0');
}










