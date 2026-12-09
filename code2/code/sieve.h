#ifndef _SIEVE
#define _SIEVE

#include<iostream>
#include "int.h"

using namespace std;

class SievePrime
{
  public:
  const static int MAXP=256;

  // we test for squares for y=x+km mod p given k

  int16 p;
  bit sq[MAXP];
  int16 koffset;
  int16 minv,mmodp;

  void build(int64 x, int64 m)
  {
    int32 xmodp=x%p;
    int32 negx=(p-xmodp)%p;
    mmodp=m%p;
    minv = powmod(mmodp,p-2,p);
    for(int k=0; k<p; k++) sq[k]=0;
    for(int32 k=1; k<p; k++)
    {
      int16 y=(minv*(k*k+negx)%p)%p;
      sq[y]=1;
    }
    koffset=0;
  }

  inline void setx(int64 x)
  {
    int32 xmodp=x%p;
    koffset=(xmodp*minv)%p;
  }

  inline bool issq(int32 kin)
  {
    int32 k=(kin+koffset)%p;
    return sq[k];
  }

};

#ifndef sieveprimes
#define sieveprimes 16
#endif

class SieveBlock
{
  public:
  const static int slen=sieveprimes;
  SievePrime s[slen];

  int64 m;
  int64 x;

  inline void setmx(int64 xin, int64 min)
    { x=xin; m=min; }


  void setprimes(int start)
  // fills in slen=32 primes, starting with first prime >=start 
  {
    int i;
    for(i=0; i<primeslen && primes[i]<start; i++);
    for(int j=0; j<slen; j++)
      s[j].p=primes[i++];
  }

  void build()
  // make sure setmx and setprimes have been called!
  {
    for(int i=0; i<slen; i++) s[i].build(x,m);
  }

  void setx(int64 xin)
  // make sure build was called with x=0 previously
  {
    x=xin;
    for(int i=0; i<slen; i++) s[i].setx(x);
  }

  bool issq(int32 k)
  // checks if x+kM is a square modulo all the sieveprimes
  // we loop down because the first few were tested externally/directly
  {
    for(int i=slen-1; i>=0; i--)
      if( !s[i].issq(k) ) return false;
    return true;
  }

};

#endif
