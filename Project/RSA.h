#ifndef RSA_H
#define RSA_H

#include <reg51.h> 
#include "config.h"

uint16_t Get_firstPrime_p(void);	// these 2 function can't work

uint16_t Get_SecondPrime_q(void);


/* selection for simple public key, such that it's coprime with phi_n  - using gcd func*/ 
uint16_t selectPubKey(uint16_t phi_n);

/* get the private key (d) as the modulo inverse of the public key (e) in phi_n field - using the extended-Euclidean Algorithm */
uint16_t GetPrivKey(uint16_t e, uint16_t phi_n);


/* after setup phase */ 
void display_RSA_parameters(uint16_t e, uint16_t d, uint16_t phi_n);

void Encryption_process(uint16_t e, uint16_t n);

void RSA_test(uint16_t e, uint16_t n, uint16_t d);

void Decryption_process(uint16_t d, uint16_t n);










#endif /* RSA_H */