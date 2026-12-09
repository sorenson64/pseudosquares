#ifndef _INT
#define _INT

// Integer utility routines and type definitions

#include<stdio.h>
#include<stdint.h>
#include<math.h>

typedef int16_t smallint;
typedef uint64_t largeint;
typedef char bit;


// small primes - 10 per line
const smallint P[]= {
    2,  3,  5,  7, 11, 13, 17, 19, 23, 29,
   31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
   73, 79, 83, 89, 97,101,103,107,109,113,
  127,131,137,139,149,151,157,163,167,173,
  179,181,191,193,197,199,211,223,227,229,
  233,239,241,251,257,263,269,271,277,281,
  283,293,307,311,313,317,331,337,347,349,
  353,359,367,373,379,383,389,397 };
const smallint Plen=78; 


// testing for squares
int issquare(largeint x)
{
  largeint root = (largeint) llroundl(sqrtl((long double)x));
  return (root*root == x);
}

// GCD and inverse functions
smallint gcd(smallint x, smallint y)
{
  if(x<0) x= -x; if(y<0) y= -y;
  smallint r;
  while(y!=0) { r=x%y; x=y; y=r; }
  return x;
}

smallint extgcd(smallint a, smallint b, smallint *x, smallint *y)
{
  smallint ux=1,uy=0,vx=0,vy=1,u=a,v=b,r,rx,ry,q;
  smallint asign=1, bsign=1;
  if(a<0) { a=-a; asign=-1; }
  if(b<0) { b=-b; bsign=-1; }
  while(v>0)
  {
    q=u/v; r=u-q*v;
    rx=ux-q*vx; ux=vx; vx=rx;  ry=uy-q*vy; uy=vy; vy=ry; 
    u=v; v=r;
  }
  *x=asign*ux; *y=bsign*uy;
  return u;
}

// returns the inverse of x modulo m
smallint inv(largeint x, smallint m)
{
  smallint a,b,g;
  g=extgcd((smallint)(x%m),m,&a,&b);
  if(g!=1) return 0;
  if(a>0 && a<m) return a;
  if(a>0) return a%m;
  if(a>-m) return m+a;
  return m-((-a)%m);
}

#endif
