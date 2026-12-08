#ifndef _FILTER
#define _FILTER

#include "bigint.h"
#include "gcd.h"

inline bigint min(bigint x, bigint y)
  { return x<y ? x : y; }

class Filter
{
  long modulus;
  long numsq;
  bigint k;
  bigint here;
  char *issq;
  int *gaps;
  bigint *jumps;
  //const static int maxmod = 13*17*31;
  const static int maxmod = 36000;

/*
  char issq[maxmod];
  int gaps[maxmod];
  bigint jumps[maxmod];
*/

public:

  Filter(long m, int print=0)
  {
    numsq=0;
    k=1;
    modulus=m;
//    if(m>maxmod) { cerr << m << "> maxmod=" << maxmod <<endl; exit(1); }
    if(print) cout << "Filter: modulus="<<m << endl;
/**/
    issq = new char[m];
    gaps = new int[m];
    jumps = new bigint[m];
/**/
    if(print) cout << "Finding squares...\n";
    dosquares();
    if(print) cout << "Computing gaps...\n";
    dogaps();
  }

  inline int issquare(bigint x)
    { return (x<modulus)? issq[(int)x] : issq[(int)(x%modulus)]; }
/**/
  ~Filter() { delete [] issq; delete [] gaps; delete [] jumps; }
/**/

  void list(long start, long end, ostream & os)
  {
    int x=start;
    if(!issq[x%modulus]) x+=gaps[x%modulus];
    for(;x<end; x+=gaps[x%modulus])
      os << x << " ";
    os << endl;
  }

  void listj(long start, long end, ostream & os)
  {
    int x=start;
    if(!issq[x%modulus]) x+=jumps[x%modulus];
    for(;x<end; x+=jumps[x%modulus])
      os << x << " ";
    os << endl;
  }

  void dosquares()
  {
    int i;
    for(i=0; i<modulus; i++) issq[i]=0;
    for(i=1; i<modulus; i++)
        issq[((long long)i*i)%modulus]=1;
    for(i=0; i<modulus; i++)
    {
      if(gcd(i,modulus)>1) issq[i]=0;
      if(issq[i]) numsq++;
    }
  }

  void dogaps()
  {
    int i,g;
    // assumes issq[1]==1
    gaps[0]=1;
    g=1;
    for(i=modulus-1; i>=1; i--)
    {
      g++;
      jumps[i]=gaps[i]=g;
      if(issq[i]) g=0;
    }
  }

  void dojumps(bigint kin)
  {
    bigint inverse;
    if(kin<0) { cout << "Error: k<0.\n"; exit(1); }
    k=kin;
    if(gcd((long)(k%modulus),modulus)>1)
      { cout << "Error: gcd(k,m)>1.\n"; exit(1); }
    if(k*modulus<0) { cout << "Error: k*modulus<0.\n"; exit(1); }
//cout << "Computing inverse of " << modulus << " mod " << k << endl;
    inverse = inv((bigint)modulus,k);
//cout << "Got " << inverse << endl;
    if(inverse<0) { cout << "Error: inverse<0.\n"; exit(1); }
    if((inverse*modulus)%k!=1)
      { cout << "Error: incorrect inverse! "<<inverse<< " " << modulus
             << " " << k <<endl;
        exit(1); }
    int i;
    long sum=0;
    for(int j=0; j<modulus; j++)
    {
      jumps[j]=k*modulus; // higher than maximum should be
      for(sum=gaps[j]; sum<=modulus; sum += gaps[(j+sum)%modulus])
      {
        bigint y= (inverse * sum)%k;
	y = (k-(y%k))%k;
	jumps[j] = min(jumps[j], sum+y*modulus);
      }
    }
  }
  inline long m() { return modulus; }

  inline bigint size() { return k*modulus; }
  inline long count() { return numsq; }

  inline bigint jump(bigint x) { return jumps[(int)(x%modulus)]; }

  inline bigint reset(bigint start) // returns first one!
  {
//cout << "**in Reset: start="<<start
//     << " m="<<modulus<<" %m="<< (int)(start%modulus) <<endl;
    if(issq[(int)(start%modulus)]) here=start;
    else here=start+jump(start);
    return here;
  }
  inline bigint next()
  {
    here+=jump(here);
    return here;
  }

  void print(ostream & o)
  {
    o << modulus << ": count=" << count() << " size=" << size()
      << " ratio=" << ((double) count()) / m() << endl;
//return;
    if(k==1) return;
    int i;
    for(i=0; i<modulus; i++)
      if(issq[i]) o << i << " ";
    o << endl;
    for(i=0; i<modulus; i++)
      o <<(int)issq[i] << " ";
    o << endl;
    for(i=0; i<modulus; i++)
      o <<(int)gaps[i] << " ";
    o << endl;
    if(k==1) return;
    for(i=0; i<modulus; i++)
      o <<jumps[i] << " ";
    o << endl;
  }
};

#endif
