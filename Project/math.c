#include "math.h"


	/* modulo exponetiation based on SQ & MUL algorithm */ 
uint16_t mod_exp (uint16_t base, uint16_t exp, uint16_t mod)
{		
		char exp_size=16;
		uint32_t result;
		
		if(exp == 0) 
			return 1;
		
		//move the MSB of exp till it react max index
		while(!(exp & 0x8000))
		{
			exp = exp <<1;
			exp_size = exp_size - 1;
		}
		
		//for MSB in exp
		result = base;
		exp = exp << 1;
		
		//for the rest of the bits
		while(exp_size > 1)
		{
			result =(result*result)%mod;						// square 
			if(exp & 0x8000) 
				result = (result * base) % mod;					// and Multiply (if bit = 1)
			
			exp = exp << 1;
			exp_size = exp_size - 1;
		}
		
		return result;
}


/* get the greatest common divisor */ 
uint16_t gcd (uint16_t a_big, uint16_t b_small)		// should pass the parameter this way (Bigger number ,smaller)
{
	uint16_t temp; 
	
	while(b_small != 0)
	{
		temp = b_small; 
		b_small = a_big % b_small; 
		a_big = temp;  
	}
	
	return a_big; 
}


/* primality test based on fermat theorem - using mod exp */ 

uint8_t fermat_primality_test(uint8_t p_candidate)	
{
	
	uint8_t a_testbase; 
	uint8_t a_test_arr[5] = {2, 3, 5, 7, 13};		
	uint8_t i; 
	
    // 1. Basic cases: 0, 1 are not prime; 2, 3 are prime
	
    if (p_candidate <= 1) 
		return 0;				// 0 for false 
	
    for (i=0; i<sizeof(a_test_arr); i++)
    {
        if (p_candidate == a_test_arr[i])
            return 1;           // all are primes (but low values) 
    }
    
	
    // 2. Even numbers greater than 2 are not prime
	
    if (p_candidate % 2 == 0) 
		return 0;

	
    // 3. Fermat's Little Theorem: a^(n-1) = 1 (mod n) (security level 5)
    
	for (i=1; i<=5; i=i+1)
	{
		a_testbase = a_test_arr[i-1]; 			
		if(mod_exp(a_testbase, p_candidate - 1, p_candidate) != 1)
            return 0; 			// it is then composite 
	}


    return 1;		// if it passes the 5-time test, it's good probability to be true prime 
}
