#ifndef _SPOKE
#define _SPOKE

#include<iostream>
#include "int.h"
using namespace std;

class Spoke
{
  public:
  const static int MAXP=128;
  int64 m; // input modulus (product of previous primes)
  int16 p, mmodp; // the prime (or product thereof)
  int16 pos; // current squares position for iteration
  int64 val; // current squares value for iteration
  int16 numsq; // number of squares
  int16 numleft; // number left to iterate (count down)
  int64 jump[MAXP];
  int16 jmodp[MAXP];
  bit issq[MAXP];

  inline int64 first(int64 x) 
  { 
    pos=x%p; val=x; numleft=numsq-1; 
    if(!issq[pos])
      { val+=jump[pos]; pos=(pos+jmodp[pos])%p; }
    return val;
  }

  inline int64 next() 
  { 
    numleft--;
    val += jump[pos];
    pos = (pos+jmodp[pos])%p;
    return val;
  }

  inline bool hasNext() { return (numleft>0);}

  void init(int16 pin, int64 min)
  {
    p=pin; m=min;
    mmodp=m%p;
    dosquares();
    dojumps();
  }

  void print(ostream & os)
  {
    os << "p=" << p << " m=" << m
       << " m mod p=" << mmodp << endl;
    for(int i=0; i<p; i++)
      os << (issq[i]?'1':'0');
    os << endl;
    for(int i=0; i<p; i++)
      os << jump[i] << " ";
    os << endl;
    for(int i=0; i<p; i++)
      os << jmodp[i] << " ";
    os << endl << endl;
  }
  
  private:
  void dosquares()
  {
    for(int i=0; i<p; i++)
      issq[i]=0;
    for(int i=1; i<p; i++)
      if(gcd(i,p)==1)
        issq[ (i*i)%p ]=1;
    numsq=0;
    for(int i=1; i<p; i++)
      if(issq[i]) numsq++;
  }
  void dojumps()
  {
    for(int j=0; j<p; j++)
      for(int k=1; k<p; k++)
        if( issq[ (j+k*mmodp)%p ] )
        {
           jump[j]=k*m; jmodp[j]=(k*mmodp)%p;
           break;
        }
  }
};

#endif
