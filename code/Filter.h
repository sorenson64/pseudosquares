#ifndef _FILTER
#define _FILTER

#include <iostream>
#include <iomanip>
#include "bigint.h"
#include "gcd.h"
#include "Bitvector.h"

// assumes 64-bit signed integers for input modulus and jumps
// uses 64 or 32-bit integers for iterators
class Filter
{

private:
  int64_t k, here;
  int64_t shere;
  int32_t modulus, numsq, herem, multiplier, offset;
//  char *issq;
  BitvectorP issq; // packs the bit vector
  int32_t *gaps;
  int64_t *jumps;
  int32_t *jumpsm;

  int32_t *spos; // for the s-list
  int64_t *sjump;

public:

  static long long count_issquare, count_jump, count_reset, count_next,
    count_rebuild, count_sreset, count_snext;

  static void resetcounters()
    { count_issquare=count_jump=count_reset=count_next=count_rebuild
      =count_sreset=count_snext=0; }

  static void printcounters(ostream & os)
  {
    const int width=25;
    os << "count_issquare= ";
    os << setw(width) << count_issquare << endl;
    os << "count_jump=     ";
    os << setw(width) << count_jump << endl;
    os << "count_reset=    ";
    os << setw(width) << count_reset << endl;
    os << "count_next=     ";
    os << setw(width) << count_next << endl;
    os << "count_rebuild=  ";
    os << setw(width) << count_rebuild << endl;
    os << "count_sreset=   ";
    os << setw(width) << count_sreset << endl;
    os << "count_snext=    ";
    os << setw(width) << count_snext << endl;
  }

  Filter() { gaps = NULL; jumps = NULL; jumpsm = NULL; }

  // m is the modulus for this filter
  Filter(int32_t m, int32_t mult=1, int32_t shift=0) 
  {
    modulus=m;
    gaps = NULL; jumps = NULL; jumpsm = NULL;
    spos = NULL; sjump = NULL;

    issq.setsize(modulus);
    rebuild(mult,shift);
  }

  void build(int32_t m, int32_t mult=1, int32_t shift=0) 
  {
    modulus=m;
    if(gaps!=NULL) delete[]gaps;
    if(jumps!=NULL) delete[]jumps;
    if(jumpsm!=NULL) delete[]jumpsm;
    if(spos!=NULL) delete[]spos;
    if(sjump!=NULL) delete[]sjump;
    gaps = NULL; jumps = NULL; jumpsm = NULL;
    spos = NULL; sjump = NULL;


    issq.setsize(modulus);
    rebuild(mult,shift);
  }

  void rebuild(int32_t mult, int32_t shift=0) // does not change modulus
  {
    mult%=modulus; shift%=modulus;
    while(mult<0) mult+=modulus; // make it positive
    while(shift<0) shift+=modulus; // make it positive
    numsq=0; k=1; multiplier=mult%modulus; offset=shift%modulus;
    dosquares();
    count_rebuild++;
  }

  inline void rebuild(bigint mult, bigint shift=0)
  { rebuild((int32_t)(mult%modulus),(int32_t)(shift%modulus)); }

  inline bool issquare(bigint x) { count_issquare++; 
      return issq[(int)(x%modulus)]; }
  inline bool issquare(int64_t x) { count_issquare++; 
      return (x<modulus)? issq[(int)x] : issq[(int)(x%modulus)]; }
  inline bool issquare(int32_t x) { count_issquare++; 
      return (x<modulus)? issq[(int)x] : issq[(int)(x%modulus)]; }
  ~Filter() 
    { if(gaps!=NULL) delete [] gaps; 
      if(spos!=NULL) { delete [] spos; delete [] sjump; }
      if(jumps!=NULL) { delete [] jumps; delete [] jumpsm; }}

  void dosquares()
  {
    int64_t i; // modulus is half the bits of i, so squaring is OK
    int64_t invmultiplier = inv((long)multiplier,(long)modulus);
    issq.clearall();
    for(i=1; i<modulus; i++)
      if(gcd((long)i,(long)modulus)==1)
        issq.set((invmultiplier*((i*i)%modulus-offset+modulus))%modulus);
    numsq=0;
    for(i=0; i<modulus; i++)
    {
      //if(gcd((long)i,(long)modulus)>1) issq.clear(i); //issq[i]=0;
      if(issq[i]) numsq++;
    }
  }

  void dogaps()
  {
    int i,g;
    if(gaps!=NULL) delete [] gaps;
    gaps = new int32_t[modulus];
    // assumes issq[1]==1
    gaps[0]=1;
    g=1;
    for(i=modulus-1; i>=1; i--)
    {
      g++;
      gaps[i]=g;
      if(issq[i]) g=0;
    }
  }

  void dojumps(int64_t kin)
  {

    if(kin<0) { cout << "Error: k<0.\n"; exit(1); }
    k=kin;

    if(jumps !=NULL) delete [] jumps;
    if(jumpsm !=NULL) delete [] jumpsm;
    jumps = new int64_t[modulus];
    jumpsm = new int32_t[modulus];

    if(gcd((long)k%modulus,(long)modulus)>1)
      { cout << "Error: gcd(k,m)>1, with modulus "<<modulus<<endl; exit(1); }
    if(k*modulus<0) { cout << "Error: k*modulus<0.\n"; exit(1); }

    int64_t *temp = new int64_t[modulus];
    int32_t *tempm = new int32_t[modulus];

    for(int i=0; i<modulus; i++)
      { temp[i]=i*k; tempm[i]=temp[i]%modulus; }

    for(int j=0; j<modulus; j++)
    {
      for(int i=1; i<modulus; i++)
        if(issq[(j+tempm[i])%modulus])
        {
          jumps[j]=temp[i];
          break;
        }
    }
    delete [] temp;
    delete [] tempm;
    for(int j=0; j<modulus; j++)
      jumpsm[j]=(j+jumps[j])%modulus;
  }

  inline int32_t m() { return modulus; }
  inline int64_t size() { return k*modulus; }
  inline int32_t count() { return numsq; }
  inline int32_t mult() { return multiplier; }
  inline double getratio() { return ((double) count()) / m() ; }

  inline int64_t jump(int64_t x) 
    { count_jump++; return jumps[x%modulus]; }

  inline int64_t reset(int64_t start) // returns first one!
  {
    count_reset++;
    if(issquare(start)) here=start;
    else here=start+jump(start);
    herem = here%modulus;
    return here;
  }
  inline int64_t next()
  {
    count_next++;
    here+=jumps[herem];
    herem=jumpsm[herem];
    return here;
  }

  void tests(ostream & os = cout)
  {
    for(int i=0; i<numsq; i++)
      os << sjump[i] << " ";
    os << endl;
    int i=1;
    for(int cnt=0; cnt<numsq; cnt++)
    {
      os << jumps[i] << " ";
      i=jumpsm[i];
    }
    os << endl;
  }

  void sbuild()
  {
    if (spos!=NULL) { delete[] spos; delete [] sjump; }
    spos = new int32_t[modulus];
    sjump = new int64_t[numsq];

    int j=0;
    // compute the sjump table
    for(int i=0; i<numsq; i++)
    {
      j=jumpsm[j]; spos[j]=i; sjump[i]=jumps[j];
    }
    // fill out spos for nonsquares
    for(int i=0; i<modulus; i++)
      if(!issq[i]) spos[i]=spos[jumpsm[i]];
  }

  inline int64_t sreset(int64_t start)
  {
    count_sreset++;
    if(issquare(start)) here=start;
    else here=start+jump(start);
    shere = spos[here%modulus];
    return here;
  }
  inline int64_t snext()
  {
    count_snext++;
    if(shere>=numsq) shere=0;
    here=here+sjump[shere++];
    return here;
  }

  void print(ostream & o)
  {
    o << modulus << ": count=" << count() << " size=" << size()
      << " multiplier=" << mult()
      << " ratio=" << ((double) count()) / m() << endl;
    if(modulus>160) return;
    o << issq;

    if(gaps!=NULL)
    {
      for(int i=0; i<modulus; i++)
        o <<(int)gaps[i] << " ";
      o << endl;
    }

    if(jumps==NULL || jumpsm==NULL) return;
    for(int i=0; i<modulus; i++)
      o <<jumps[i] << " ";
    o << endl;
    for(int i=0; i<modulus; i++)
      o <<jumpsm[i] << " ";
    o << endl;
    if(spos==NULL || sjump==NULL) return;
    for(int i=0; i<modulus; i++)
      o << spos[i] << " ";
    o << endl;
    for(int i=0; i<numsq; i++)
      o << sjump[i] << " ";
    o << endl;
  }
};

long long Filter::count_rebuild=0;
long long Filter::count_issquare=0;
long long Filter::count_jump=0;
long long Filter::count_reset=0;
long long Filter::count_next=0;
long long Filter::count_sreset=0;
long long Filter::count_snext=0;

#endif
