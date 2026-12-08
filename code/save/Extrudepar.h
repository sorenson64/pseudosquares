#include <math.h>
#include <stdlib.h>
#include "Filter.h"
#include "Primelist.h"

class Extrude
{
public:
  typedef Filter * Filterp;

  Filter fpar; // filter over which we parallelize
  Filter fsave; // filter over which we benchmark/save state
  Filterp *f1;
  int f1len;
  Filterp *f2;
  int f2len;
  Filterp *f3;
  int f3len;
  Primelist P;

  typedef void (*checkpointtype)(int,int); // checkpoint function

  checkpointtype checkpoint;

  // parmod: modulus to use for parallelization
  // savemod: modulus to use for benchmark/saving
  //   NOTE: we assume parmod, savemod are not multiples of 5
  //     AND no primes in parmod, savemod are above p1
  // p1: limit for primes for generating residues (p1>5)
  // p2: limit for primes for filtering (p2>p1)
  // p3: limit for primes for noting qr in output (p3>p2)

  Extrude(int p1, int p2, int p3, long parmod, long savemod,
    checkpointtype cp):
    fpar(parmod), fsave(savemod), P(p3), checkpoint(cp)
  {
    int i,p;

    f1 = new Filterp[p1]; f1len=0;
    f2 = new Filterp[p2]; f2len=0;
    f3 = new Filterp[p3]; f3len=0;

    fpar.dojumps(24);
    fsave.dojumps(fpar.size());

    // build f1 Filter list
    
    P.reset(); P.next(); P.next(); // discard 2,3 (we use 24 as input mod.)
    f1[f1len++] = new Filter(P.next()); // should be 5
    f1[0]->dojumps(fsave.size());

    for(p=P.next(); p<=p1; p=P.next()) // loop over primes below p1
    {
      if(gcd(p,parmod*savemod)==1)
      {
        f1[f1len] = new Filter(p);
        f1[f1len]->dojumps(f1[f1len-1]->size());
        f1len++;
      }
    }

    // The first filter after the gen. ones should use 3 primes
    f2[f2len++] = new Filter( p * P.next() * P.next() );
    // The next two filters should use 2 primes
    f2[f2len++] = new Filter(  P.next() * P.next() );
    f2[f2len++] = new Filter(  P.next() * P.next() );

    p=P.next();
    // Now finish off lists 2 and 3
    for(i=0; i<P.length(); i++)
    {
      if(p<=P[i] && P[i]<=p2)
      {
        f2[f2len++] = new Filter(P[i]);
      }
      if(P[i]>p2 && P[i]<=p3)
        f3[f3len++] = new Filter( P[i] );
    }
  }
  ~Extrude()
  {
    for(int i=0; i<f1len; i++) delete  f1[i];
    for(int i=0; i<f2len; i++) delete  f2[i];
    for(int i=0; i<f3len; i++) delete  f3[i];
    delete [] f1;
    delete [] f2;
    delete [] f3;
  }

  inline int issq(bigint x)
  {
    long double s=sqrtl((long double)x);
    bigint si=(bigint)(s+0.5);
    return (si*si==x);
  }

  void print(ostream &os)
  {
    os << "Par filter:\n";
    fpar.print(os);
    os << "Save filter:\n";
    fsave.print(os);
    os << "F1 list:\n";
    for(int i=0; i<f1len; i++) f1[i]->print(os);
    os << "F2 list:\n";
    for(int i=0; i<f2len; i++) f2[i]->print(os);
    os << "F3 primes:\n";
    for(int i=0; i<f3len; i++) os << f3[i]->m() << " ";
    os << endl;
  }

  int applyfilters(bigint x)
  {
    for(int j=1; j<f2len; j++)
      if(!f2[j]->issquare(x))
        { return 0; }
    return !issq(x);
  }

  long long work;

  void list(bigint a,const bigint &b, int f=-2, ostream & os=cout, 
    int parcnt=0, int savecnt=0, int id=0, int np=0, char sep='\n')
  {
//cout << "**LIST called: (" << a <<","<<b<<") f="<<f<<" cnts="<<parcnt<<","
//     <<savecnt<<" id,np="<<id<<","<<np<<endl;
//{
//if(f==-2) fpar.print(os);
//else if(f==-1) fsave.print(os);
//else f1[f]->print(os);
//os.flush();
//}
    bigint i;
    long cnt;
    if(f==-2) work=0;
    if(f==-2 && a%24!=1) a+=(24-(a%24))%24+1;

    if(f==-2) // use parallel filter
      for(i=fpar.reset(a),cnt=0; cnt<fpar.count(); cnt++,i=fpar.next())
      {
        if(cnt%np==id && cnt>=parcnt)
          list(i,b,f+1,os,cnt, (cnt>parcnt?0:savecnt),id,np);
      }
    else if(f==-1) // use save filter
      for(i=fsave.reset(a),cnt=0; cnt<fsave.count(); cnt++,i=fsave.next())
      {
//cout << "**Inside LIST: cnt="<<cnt<<" savecnt="<<savecnt<<endl;
        if(cnt>=savecnt)
        {
          (*checkpoint)(parcnt,cnt);
          if(id==0) { cout << "** Checkpoint " << parcnt <<" "<<cnt<<endl;
            system("date"); cout.flush(); }
          list(i,b,f+1,os);
        }
      }
    else if(f<f1len-1)
      for(i=f1[f]->reset(a),cnt=1; cnt<=f1[f]->count(); cnt++,i=f1[f]->next())
        list(i,b,f+1,os);
    else
      for(i=f1[f]->reset(a); i<=b; work++,i=f1[f]->next())
        // separate f2[0] to optimize - it will filter 7/8ths or more
        if(f2[0]->issquare(i) && applyfilters(i))
        {
          os << setw(26) << i ;
          for(int j=0; j<f3len; j++)
            if(f3[j]->issquare(i)) os << " @"<< f3[j]->m() ;
            else os << "     ";
          os << sep;
          //printchar(i,os);
        }
  }

  long double estimate(bigint bound)
  {
    long double iters = ((long double)bound)/f1[f1len-1]->size();
    if(iters<1) iters=1;
    bigint squares=1;
    for(int i=0; i<f1len; i++) squares *= f1[i]->count();
    long double total=squares*iters;
    return total;
  }

  long double yield(bigint bound)
  {
    bigint est = estimate(bound);
    int j;
    for(j=0; j<f2len; j++)
      est *= f2[j]->count() / ((long double)f2[j]->m());
    return est;
  }

  void printchar(bigint x, ostream & os=cout)
  {
    os << "\t";
    //for(int i=2; P[i]<=f1[f1len-1]->m(); i++)
     // os << (x%P[i]) <<"%"<<P[i] << " ";
    //os << endl;
    os << "\t";
      os << (x%fpar.m()) <<"%"<<fpar.m() << " ";
      os << (x%fsave.m()) <<"%"<<fsave.m() << " ";
    for(int j=0; j<f1len; j++)
      os << (x%f1[j]->m()) <<"%"<<f1[j]->m() << " ";
    os << endl;
  }
};
