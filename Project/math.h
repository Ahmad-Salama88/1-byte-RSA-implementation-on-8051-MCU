#ifndef MATH_H
#define MATH_H

#include <reg51.h>
#include "config.h"

/* modulo exponetiation based on SQ & MUL algorithm */ 
uint16_t mod_exp (uint16_t base, uint16_t exp, uint16_t mod);

/* primality test based on fermat theorem - using mod exp */ 
uint8_t fermat_primality_test(uint8_t p_candidate);

/* get the greatest common divisor */ 
uint16_t gcd (uint16_t a_big, uint16_t b_small);		// should pass the parameter this way (Bigger number ,smaller)














#endif