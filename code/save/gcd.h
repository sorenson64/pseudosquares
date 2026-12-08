#ifndef _GCD
#define _GCD

#include "bigint.h"


  bigint gcd(bigint x, bigint y)
  {
    if(x<0) x= -x; if(y<0) y= -y;
    bigint r;
    while(y!=0) { r=x%y; x=y; y=r; }
    return x;
  }

  // long version for speed
  long gcd(long x, long y)
  {
    if(x<0) x= -x; if(y<0) y= -y;
    long r;
    while(y!=0) { r=x%y; x=y; y=r; }
    return x;
  }

  // recursive Euclidean algorithm for extended gcds
  bigint extgcd(bigint x, bigint y, bigint &a, bigint &b)
  {
    bigint g;
    if(x<0) { g=extgcd(-x,y,a,b); a=-a; return g; }
    if(y<0) { g=extgcd(x,-y,a,b); b=-b; return g; }
    if(x<y) { return extgcd(y,x,b,a); }
    if(y==0) { a=1; return x; }

    bigint a1,q=x/y;
    g=extgcd(y, x%y, a1, a);
    b=a1-a*q;
    return g;
  }

  // returns the inverse of x modulo m
  bigint inv(bigint x, bigint m)
  {
    bigint a,b,g;
    g=extgcd(x,m,a,b);
    if(g!=1) return 0;
    return (a>0)? a%m : m-((-a)%m);
  }


#endif
