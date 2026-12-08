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
  Filterp *C;
  int Clen;

  Extrude(int n, int m, int l) // n is limit for primes to use (n>=5 needed)
  {
    Primelist P(n);
    A = new Filterp[n];
    int i;
    A[0]=new Filter(5);
    A[0]->dojumps(24);
    for(i=3; i<P.length(); i++)
    {
      A[i-2]= new Filter(P[i]);
      A[i-2]->dojumps(A[i-3]->size());
    }
    Alen=P.length()-2;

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

    P.find(l);
    C = new Filterp[l-m];
    Clen=0;
    for(i=0; i<P.length(); i++)
      if(P[i]>m && P[i]<=l)
        C[Clen++]=new Filter(P[i]);
  }
  ~Extrude()
  {
    for(int i=0; i<Alen; i++)
      delete  A[i];
    for(int i=0; i<Blen; i++)
      delete  B[i];
    for(int i=0; i<Clen; i++)
      delete  C[i];
    delete [] A;
    delete [] B;
    delete [] C;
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
      if(!B[j]->issquare(x))
        {
          //cout << x << " failed on " << B[j]->m() << endl;
          return 0;
        }
    return !issq(x);
  }

  long long work;

  void list(long long a, long long b, ostream & os, char sep=' ', int f=0)
  {
    long long i,cnt;
    if(f==0) work=0;
    if(f==0 && a%24!=1) a+=(24-(a%24))%24+1;
    if(f<Alen-1)
      for(i=A[f]->reset(a),cnt=1; cnt<=A[f]->count(); cnt++,i=A[f]->next())
        list(i,b,os,sep,f+1);
    else
      for(i=A[f]->reset(a); i<=b; work++,i=A[f]->next())
        if(applyfilters(i))
        {
          os << setw(26) << i ;
          for(int j=0; j<Clen; j++)
            if(C[j]->issquare(i)) os << " @"<< C[j]->m() ;
            else os << "     ";
          os << sep;
        }
  }

  double estimate(long long bound)
  {
    double iters = ((double)bound)/A[Alen-1]->size();
    if(iters<1) iters=1;
    long long squares=1;
    for(int i=0; i<Alen; i++) squares *= A[i]->count();
    double total=squares*iters;
    return total;
  }

  double yield(long long bound)
  {
    double est = estimate(bound);
    int j;
    for(j=0; j<Blen; j++)
      est *= B[j]->count() / ((double)B[j]->m());
    return est;
  }
};
