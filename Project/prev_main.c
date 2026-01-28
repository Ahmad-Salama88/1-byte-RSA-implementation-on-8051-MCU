#include <reg51.h>
#include "config.h"
#include "uart.h"
#include "math.h"
#include "lcd.h"


sbit Start_sw = P2^3; 
//sbit Encrypt_led = P2^4; 
//sbit Decrypt_led = P2^5; 

uint16_t p,q;		// to large prime numbers - I found that I have to make them 16 bit (even 8-bit is needed) to prevent the wrong user input 
uint16_t n; 		// n = p*q
uint16_t phi_n; 	// n = (p-1)*(q-1)
uint16_t e,d; 		// public and private keys
uint16_t x,x_dash; 		// variable to assign and calculate both plain text and ciphter text (no need for 2 separated variables)



/********************/ 

void main() 
{
	
	uint8_t op; 	 // it determines the needed operation: Encrypt or Decrypt 
	 
    //lcd_init(); 	 // Initialize LCD
	uart_init();	 // Initialize UART serial 
	 
	

			
    while (1) 
	{
		
		uart_send_string("Push the \"Start button\"\r");
			  //lcd_string("Push the \"Start button\""); 
			  
		while(Start_sw != 0);			// wait until start is perssed
		
		uart_send_string("\rEnter first prime p in range of 255, \r in 3 characters \r");
			  //lcd_string("Enter P");
			  
		p = uart_receive_Byte(); 	 	// * receive a byte (3 ascii cahacters) *
		
		if(fermat_primality_test(p) == 1 && p<256)	
		{
			uart_send_string("Good, p you entered is a valid prime\r"); 
				//lcd_string("Good, p you entered is a valid prime");		// I can send through the serial too ? (also a green led? )
			
			delay_ms(1000); 											// maybe make it 0.5s ?
			
			uart_send_string("Enter second prime q in range of 255\r"); 
				//lcd_string("Enter second prime q in range of 255\n");
			
			q = uart_receive_Byte();
			
			if(fermat_primality_test(q) == 1 && q<256)
			{
					  				  
				uart_send_string("\r Okay, valid q,\rNow calculating the parameters");
					//lcd_string("Okay, valid q, Now calculating the parameters"); 
					
				// calculating RSA parameters //
				n = p*q;
				phi_n = (p-1)*(q-1); 
				e = selectPubKey(phi_n); 			// select e from phi_n field such that e is coprime with phi_n
				d = GetPrivKey(e,phi_n); 			// get the private key as the inverse of the public key in phi_n field (using EEA)
				
				uart_send_string("\r\re selected is: "); 
				uart_send_2Bytes(e);
				
				uart_send_string("\r - And d selected is: "); 
				uart_send_2Bytes(d);
				
				uart_send_string("in mod of "); 
				uart_send_2Bytes(phi_n);
				
				
				
				uart_send_string("\rSetup is done."); 
					//lcd_string("Setup is done."); //...
				
				// setup phase is done  
				// The Encryption/Decyption operation 
				
				do				
				{
					uart_send_string("Now, Send 'E' for Encryption or \r 'D' for Decryption or anything to exit\r");
					op = uart_receive();
					
					if(op == 'E') 
					{
						
						//Encrypt_led = 1; 
						//Decrypt_led = 0; 
						
						uart_send_string ("Enter the plaint text And terminate with Enter: ");
						
						do {
							x = uart_receive();
							x_dash = mod_exp(x,e,n); 			// RSA encryption is exponentiation to e in n-field 
							uart_send((x_dash>>8));
							uart_send((x_dash));
							
							//x_dash = mod_exp(x_dash,d,n); 
							//uart_send('\r');
							//uart_send((x_dash>>8));
							//uart_send((x_dash));
							
						}
						while(x != '\r');			 
					}
				
					else if(op == 'D')
					{	
						//Encrypt_led = 0; 
						//Decrypt_led = 1; 
						
						uart_send_string("\rEnter the cipher text to decrypt\r(terminate with Enter)\r");
						
						do {
							x = uart_receive();
							x_dash = mod_exp(x,d,n); // RSA decrypt is exponentiation to d exponent in n-field 
							
							uart_send((x_dash>>8));
							uart_send((x_dash));
								// we can display the deciphered PT on lcd also
						}

						while(x != '\r'); 
						
						delay_ms(1000); 
							 
					}
		
				}
				while(op == 'E' || op == 'D');

					
				
			}
			else 
			{
				uart_send_string("\rEnter a valid q"); 
					  //lcd_string("Enter a valid q");
			}
			
			
			
		}
		
		else
		{
			uart_send_string("\rEnter a valid p"); 
			lcd_string("Enter a valid p");
		}
		
				
    }
	
	
	
}













