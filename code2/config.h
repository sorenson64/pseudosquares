#ifndef _CONFIG
#define _CONFIG

// here we define global constants in one place for simple modification

// WHEEL
// largest prime in the wheel (used for array allocation)
#define MAXP 47
// number of primes in wheel (maximum is 13 for <= 47)
#define wlen 7

// SIEVE
// number of primes for sieving - in practice no more than 30
#define MAXS 21
// largest value of a prime for sieving (space used is MAXSP * MAXS)
#define MAXSP 400

// limit for search
#define Blimit 3e12

#endif
