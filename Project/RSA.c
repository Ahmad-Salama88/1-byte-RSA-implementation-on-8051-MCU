#include <reg51.h> 
#include "uart.h"
#include "RSA.h"
#include "lcd.h"
#include "math.h"

/**********************************************************************************/

/* selection for simple public key, such that it's coprime with phi_n  - using gcd func*/ 

uint16_t selectPubKey(uint16_t phi_n)
{
	uint16_t e; 
	
	for (e = 2; e < phi_n; e++){
		if(gcd(e,phi_n) == 1)
			return e; 
	}
	
	// what if didn't find one? is it possible? 
}


/* get the private key (d) as the modulo inverse of the public key (e) in phi_n field - using the extended-Euclidean Algorithm */

uint16_t GetPrivKey(uint16_t e, uint16_t phi_n)
{
    // q: qutiont, r: reminder, t is our target 
    uint16_t q,r;
	int32_t t, t_prev, t_morePrev; 		// signed long integer (4 bytes from -65536 to +65535)
    uint16_t phi_n_reserved; 
	
	phi_n_reserved = phi_n; 
    t_morePrev = 0; 
    t_prev = 1; 
    
    do 
    {
        q = phi_n / e; 
        
        /* the main eq */ 
        t = t_morePrev - q * t_prev; 

        // update the t values 
        t_morePrev = t_prev; 
        t_prev = t; 
        
        // update for the quotient 
        r = phi_n % e; 
        phi_n = e; 
        e = r; 
    }
    while(r != 0); 
    
	
    while (t_morePrev < 0)
        t_morePrev =  t_morePrev + phi_n_reserved; 
  
    return t_morePrev; 
 
}

/**********************************************************************************/


void display_RSA_parameters(uint16_t e, uint16_t d, uint16_t phi_n)
{
	uart_send_string("* RSA Parameters: \r"); 
	uart_send_string("- Public Key(e) selected = "); 
	uart_send_2Byte_DecimalToAscii(e);
	
	uart_send_string("\r- Private Key (d) Calculated = "); 
	uart_send_2Byte_DecimalToAscii(d);
	
	uart_send_string("\r- in mod of (phi_n)= "); 
	uart_send_2Byte_DecimalToAscii(phi_n);
	uart_send_string(".\r");
		

}



void Encryption_process(uint16_t e, uint16_t n)
{
	uint16_t x,y; 
	
	//Encrypt_led = 1; 
	//Decrypt_led = 0; 
	
	uart_send_string("- PT input: "); 
	
		x = uart_receive_3digit_asciiToDecimal();
		
		if(x<256)
		{
			//encryption
			y = mod_exp(x,e,n); 			// RSA encryption is exponentiation to e in n-field 
			uart_send('\r');  
			uart_send_string("-> CT output: ");
			uart_send_2Byte_DecimalToAscii(y);
		}
		
		else 
			uart_send_string("Invalid input"); 

		
}

void Decryption_process(uint16_t d, uint16_t n)
{
	uint16_t x,y; 
	
	//Encrypt_led = 0; 
	//Decrypt_led = 1; 
	
	uart_send_string("- CT input: "); 
	
	y = uart_receive_5digit_asciiToDecimal();
	
	if(y<65536)
	{
		//decryption function
		x = mod_exp(y,d,n); 
		uart_send('\r'); 
		uart_send_string("-> PT output: ");
		uart_send_2Byte_DecimalToAscii(x);
	}

	else 
		uart_send_string("Invalid input"); 
	
}


/* 
// Recieve ascii char -> Encrypt it -> decrypt it -> resend it (so first input is the final output)
// ascii encryption and decryption (fast test)
void RSA_test(uint16_t e, uint16_t n, uint16_t d)
{
	uint16_t x,y; 
	
	//Encrypt_led = 1; 
	//Decrypt_led = 0; 
	
	uart_send_string ("Enter the plaint text And terminate with Enter:");
	
	do {
		x = uart_receive();
		y = mod_exp(x,e,n); 			// RSA encryption is exponentiation to e in n-field 
		//uart_send((y>>8));
		//uart_send((y));
		
		y = mod_exp(y,d,n); 
		uart_send('\r');
		uart_send((y>>8));
		uart_send((y));
		
	}
	while(x != '\r');	

}
*/ 
