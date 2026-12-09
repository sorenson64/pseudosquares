#include <iostream>
#include <cstdio>
#include "mpi.h"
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
  int32 ks=(s.koffset+k)%s.p;
  int16 gap=1;
  // for first four sieve primes
  //int16 k0=0, k1=0, k2=0, k3=0;
  int16 p0=b.s[0].p, p1=b.s[1].p, p2=b.s[2].p, p3=b.s[3].p; 
  int16 k0=(b.s[0].koffset+k)%p0;
  int16 k1=(b.s[1].koffset+k)%p1;
  int16 k2=(b.s[2].koffset+k)%p2;
  int16 k3=(b.s[3].koffset+k)%p3;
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

int main(int argc, char* argv[])
{
  MPI_Init(&argc,&argv);
  int id, np;
  MPI_Comm_size(MPI_COMM_WORLD,&np);
  MPI_Comm_rank(MPI_COMM_WORLD,&id);

  char outfile[50];
  sprintf(outfile,"out/%03d",id);
  ofstream out(outfile,ios::app);

  w.build(wpnumprimes, wp);
//if(id==0) cout << "1" << endl;
  b.setprimes(sievestart); // 32 primes
//if(id==0) cout << "2" << endl;
  b.setmx(0,w.m);
//if(id==0) cout << "3" << endl;
  b.build();
//if(id==0) cout << "4" << endl;
  s.init(skiplist,1,w.m);
//if(id==0) cout << "5" << endl;
  s.setm(w.m);
//if(id==0) cout << "6" << endl;
  config(w);

  if(id==0)
    cout << "Datastructures initialized...\n";

  if(resume)
  {
     w.load(); 
     if(id==0) cout << "Load from saved backup complete." << endl; 
  }
  else
    if(id==0)
      process(w.first(1),kstart,kstop,out);
    else
      w.first(1);
  int64 count=1;
  const int backup=(w.numsq/5000);
  if(id==0)
  {
    cout << "Backup= " << backup << " numsq="<< w.numsq << endl;
    cout << "Here we go!\n";
  }
  while(w.hasNext())
  {
    if(count%backup==0) 
    {
      MPI_Barrier(MPI_COMM_WORLD);
      if(id==0)
        { w.save(); cout << count << endl; }
    }
    count++;

    int64 wnext=w.next();

    if(count%np==id)
      { process(wnext,kstart,kstop,out); out.flush(); }
  }
  out.close();
  MPI_Finalize();
  return 0;
}

