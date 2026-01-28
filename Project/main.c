#include <reg51.h>
#include "config.h"
#include "uart.h"
#include "math.h"
#include "lcd.h"
#include "RSA.h"

sbit Start_sw = P2^3; 
//sbit Encrypt_led = P2^4; 
//sbit Decrypt_led = P2^5; 

uint16_t p,q;		// to large prime numbers - I found that I have to make them 16 bit (even 8-bit is needed) to prevent the wrong user input 
uint16_t n; 		// n = p*q
uint16_t phi_n; 	// n = (p-1)*(q-1)
uint16_t e,d; 		// public and private keys
// x,y; 		// variable to assign and calculate both plain text and ciphter text

uint8_t valid_p = 0;
uint8_t valid_q = 0; 

/********************/ 


void main() 
{
	
	uint8_t op; 	 // it determines the needed operation: Encrypt or Decrypt 
	 
    //lcd_init(); 	 // Initialize LCD
	uart_init();	 // Initialize UART serial 
	 
	

			
    while (1) 
	{
		
		uart_send_string("Push the \"Start button\"");
			  
		while(Start_sw != 0);			// wait until start is perssed
		
		/* Get_firstPrime_p */ 
		uart_send_string("\r\r* Enter 1-byte primes:");
		uart_send_string("\rp: ");
		p = uart_receive_3digit_asciiToDecimal(); 	 	// * receive a byte (3 ascii cahacters) - until Enter	 *
		valid_p = (fermat_primality_test(p) == 1 && p<256);
		
		if(valid_p)	{
			uart_send_string("\r-> vaild p\r"); 
			delay_ms(800); 											// maybe make it 0.5s ?
			
			/* Get_SecondPrime_q */ 
			uart_send_string("q: ");
			q = uart_receive_3digit_asciiToDecimal(); 
			valid_q = (fermat_primality_test(q) == 1 && q<256);
		}
		
		else{
				uart_send_string("-> invalid p\r\r"); 
				
		}
			
		if(valid_p && valid_q)
			{
				uart_send_string("\r-> valid q\r\r");
				//uart_send_string("\r\rOkay, valid q\rNow calculating the parameters ...\r\r");
				
				// calculating RSA parameters - it can be a struct and make a function //
				n = p*q;
				phi_n = (p-1)*(q-1); 
				e = selectPubKey(phi_n); 			// select e from phi_n field such that e is coprime with phi_n
				d = GetPrivKey(e,phi_n); 			// get the private key as the inverse of the public key in phi_n field (using EEA)
				
				delay_ms(800); 
				display_RSA_parameters(e,d,phi_n); 
				delay_ms(800); 

				uart_send_string("-> Setup done.\r"); 
				
								// setup phase is done  
							// The Encryption/Decyption operation 
				
				uart_send_string("\r\r");
				do				
				{
					uart_send_string("* Operation: "); 
					uart_send_string("\r- Enter 'E' for Encryption ,'D' for Decryption, other to exit: ");
					op = uart_receive();
					uart_send(op); 
					uart_send_string("\r\r");
					
					if(op == 'E') 
					{
						Encryption_process(e,n); 
						//RSA_test(e,n,d); 
					}	
					
					 
					else if(op == 'D')
					{	
						Decryption_process(d,n); 
							 
					}
					 
					delay_ms(500); 
					uart_send_string("\r\r");
		
				}
				while(op == 'E' || op == 'D');

					
				
			}
			else if(valid_p && !valid_q)
			{
				uart_send_string("-> invalid q\r\r"); 
			}
			
			
		
				
    }
	
	
	
}













