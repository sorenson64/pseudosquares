#include <iostream>
#include "bigint.h"
#include "wheel.h"
#include "skip.h"
#include "config.h"
#include "sieve.h"

using namespace std;

Wheel w;
SieveBlock b;
Skip s;

bool issquare(int64 x)
{
  int64 root=(int64) llround( sqrtl( (long double) x));
  return (root*root==x);
}

bool issquaremod(int64 x, int16 lowp, int16 highp)
{
  for(int i=0; primes[i]<=highp; i++)
    if( primes[i]>=lowp && legendre(x%primes[i],primes[i])!=1 )
      return false;
  return true;
}

// this function handles one wheel value
// called like this: process(w.next(), w, b, limit/m);
void process(int64 x, int32 kstart, int32 kstop, ostream &out)
{
  // build our sieve block
  //b.setmx(x,w.m);
  //b.build(); 
  b.setx(x);
  // build our skip gapper
  //s.setmx(x,w.m);
  s.setx(x);
  int32 k=kstart;
  int32 ks=s.koffset+k%s.p;
  int16 gap=1;
  // for first four sieve primes
  //int16 k0=0, k1=0, k2=0, k3=0;
  int16 p0=b.s[0].p, p1=b.s[1].p, p2=b.s[2].p, p3=b.s[3].p; 
  int16 k0=b.s[0].koffset+k%p0;
  int16 k1=b.s[1].koffset+k%p1;
  int16 k2=b.s[2].koffset+k%p2;
  int16 k3=b.s[3].koffset+k%p3;
  bit *sq0=b.s[0].sq, *sq1=b.s[1].sq, *sq2=b.s[2].sq, *sq3=b.s[3].sq;
  // make sure first one is a square
  if(s.issq[ks]!=1)
  {
    gap=s.gap[ks];
    ks+=gap; if(ks>=s.p) ks-=s.p;
    k0+=gap; while(k0>=p0) k0-=p0;
    k1+=gap; while(k1>=p1) k1-=p1;
    k2+=gap; while(k2>=p2) k2-=p2;
    k3+=gap; while(k3>=p3) k3-=p3;
    k+=gap;
  }
  // main loop over ks
  for(; k<=kstop; k+=gap)
  {
//cout << k <<" "<<b.x+k*b.m<<endl;
    if(sq0[k0] && sq1[k1] && sq2[k2] && sq3[k3])
      if(b.issq(k))
      {
        int64 y=b.x+k*b.m;
        if(issquaremod(y,b.s[sieveprimes-1].p,legend) && !issquare(y))
          { out << y << endl; out.flush(); }
      }
    gap=s.gap[ks];
    ks+=gap; if(ks>=s.p) ks-=s.p;
    k0+=gap; while(k0>=p0) k0-=p0;
    k1+=gap; while(k1>=p1) k1-=p1;
    k2+=gap; while(k2>=p2) k2-=p2;
    k3+=gap; while(k3>=p3) k3-=p3;
  }
}

int main()
{
  //const int16 *wp=primes+2; //={5,7,11,...};
  //const int16 wp[]={5,7,11,13,17, 19,23,29,31,37, 41,47};
  //const int wpnumprimes=6;
  ofstream out("main.out",ios::app); // open for append
  w.build(wpnumprimes, wp);
  b.setprimes(sievestart); // 32 primes
  b.setmx(0,w.m);
  b.build();
  s.init(skiplist,1,w.m);
  s.setm(w.m);
  config(w);
  if(resume)
    w.load();
  else
    process(w.first(1),kstart,kstop,out);
  int backupcount=1;
  const int backup=w.numsq/1000;
  while(w.hasNext())
  {
    if(backupcount%backup==0) { w.save(); cout << backupcount << endl; }
    backupcount++;

    process(w.next(),kstart,kstop,out);
    out.flush();
  }
  out.close();
  return 0;
}

