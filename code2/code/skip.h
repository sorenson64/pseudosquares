#ifndef _SKIP
#define _SKIP

#include<iostream>
#include "int.h"
using namespace std;

#ifndef SKIPPMAX
#define SKIPPMAX (43*47*53*59)
#endif

class Skip
{
  public:
  int32 p; // need not be actually prime
  bit issq[SKIPPMAX];
  int16 gap[SKIPPMAX];
  int64 m,x;
  int64 mmodp, minv;
  int32 koffset;

  void init(int32 pin, int64 xin, int64 min)
  {
    p=pin; m=min; x=xin;
    mmodp=m%p;
    dosquares();
    dogaps();
    koffset=0;
  }

  void setmx(int64 xin, int64 min)
  {
    m=min; x=xin;
    mmodp=m%p;
    dosquares();
    dogaps();
    koffset=0;
  }

  void setm(int64 min)
  {
    setmx(0,min);
    minv=gcdinv(mmodp,p);
  }

  inline void setx(int64 xin)
  // only call after using setm()
  {
    x=xin;
    koffset=((x%p)*minv)%p;
  }

  private:
  void dosquares()
  {
    int32 xmodp=x%p;
    int64 negx=(p-xmodp)%p;
    int64 minv = gcdinv(mmodp,p),y;
//    cout << minv << "\t" << negx << endl;
    for(int i=0; i<p; i++)
      issq[i]=0;
    for(int64 i=0; i<p; i++)
      if(gcd(i,p)==1)
      {
        y=(minv*((i*i+negx)%p))%p;
        issq[y]=1;
      }
//    for(int i=0; i<p; i++) cout << (issq[i]==1?"1":"0");
//    cout << endl;
  }
  void dogaps()
  {
    int32 skip=0;
    int32 i;
    // find largest square
    for(i=p-1; issq[i]==0; i--) ;
    for(int j=i-1; j>=0; j--)
    {
      gap[j]=++skip;
      if(issq[j]) skip=0;
    }
    for(int j=p-1; j>=i; j--)
      gap[j]=++skip;
  }
};

#endif
