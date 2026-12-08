#include <math.h>
#include "Filter.h"
#include "Primelist.h"

class Extrude
{
public:
  typedef Filter * Filterp;
  Filterp *A;
  int Alen;
  Filterp *B;
  int Blen;

  Extrude(int n, int m) // n is limit for primes to use (n>=5 needed)
  {
    Primelist P(n);
    A = new Filterp[n];
    int i,offset=7;
    A[0]=new Filter(5*7*11*13*17*19,1);
    //int i,offset=6;
    //A[0]=new Filter(5*7*11*13*17,1);
    A[0]->dojumps(24);
    for(i=offset+1; i<P.length(); i++)
    {
      A[i-offset]= new Filter(P[i],1);
      //A[i-2]->dojumps(A[i-3]->size());
    }
    Alen=P.length()-offset;

    P.find(m);
    B = new Filterp[m-n];
    Blen=0;
    for(i=0; i<P.length(); i++)
      if(P[i]>n && P[i]<=m)
        if(i+1<P.length() && P[i+1]<=m && P[i+1]<100)
          if(i+2<P.length() && P[i+2]<=m && P[i+2]<60)
            { B[Blen++]= new Filter(P[i]*P[i+1]*P[i+2]); i+=2; }
          else
            { B[Blen++]= new Filter(P[i]*P[i+1]); i++; }
        else
          B[Blen++]= new Filter(P[i]);
  }
  ~Extrude()
  {
    for(int i=0; i<Alen; i++)
      delete  A[i];
    for(int i=0; i<Blen; i++)
      delete  B[i];
    delete [] A;
    delete [] B;
  }

  inline int issq(long long x)
  {
    double s=sqrt((double)x);
    long long si=(long)(s+0.5);
    return (si*si==x);
  }

  void print(ostream &os)
  {
    os << "A list:\n";
    for(int i=0; i<Alen; i++) A[i]->print(os);
    os << "B list:\n";
    for(int j=0; j<Blen; j++) B[j]->print(os);
  }

  int applyfilters(long long x)
  {
    for(int j=0; j<Blen; j++)
      if(!B[j]->issquare(x)) return 0;
    return !issq(x);
  }

  long long work;

  void list(long long a, long long b, ostream & os, char sep=' ', int f=0)
  {
    long long i,cnt;
    if(f==0) work=0;
    if(f==0 && a%24!=1) a+=(24-(a%24))%24+1;

    for(int j=0; j<f; j++) cout << " ";
    cout << f <<" "<<a<<"\t["<<A[f]->reset(a)<<","<<A[f]->count()<<"]"<< endl;

    if(f<Alen-1)
      for(i=A[f]->reset(a),cnt=1; cnt<=A[f]->count(); cnt++,i=A[f]->next())
        list(i,b,os,sep,f+1);
    else
      for(i=A[f]->reset(a); i<=b; work++,i=A[f]->next())
        if(applyfilters(i))
          os << i << sep;
  }

  long double estimate(long double bound)
  {
    long double iters = bound/A[Alen-1]->size();
    if(iters<1) iters=1;
    long double squares=1;
    for(int i=0; i<Alen; i++) squares *= A[i]->count();
    return squares*iters;
  }
};
