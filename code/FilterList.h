#ifndef _FILTERLIST
#define _FILTERLIST

#include "Filter.h"
#include "bigint.h"
#include "Primelist.h"

typedef Filter *FilterP;

class FilterList
{
  FilterP *f;
  int flen;
  bigint numsq;
  bigint mprod;

public:
  inline Filter& operator[](int i)
    { return *(f[i]); }
  inline int length() const { return flen; }
  inline int64_t size() const { return f[flen-1]->size(); }
  inline int64_t m() const { return mprod; }
  inline int64_t count() const { return numsq; }
  inline long double ratio() const { return numsq<=0?1:
     size()>m()? 1.0L*size()/numsq : 1.0L*m()/numsq;  }

  inline void sbuild() { f[flen-1]->sbuild(); }

  bool issquare(bigint x)
  {
    for(int i=0; i<flen; i++)
      if(!f[i]->issquare(x)) return false;
    return true;
  }
  bool issquare(int64_t x)
  {
    for(int i=0; i<flen; i++)
      if(!f[i]->issquare(x)) return false;
    return true;
  }

  void qr(bigint x, ostream & os = cout)
  {
    os << setw(25) << x;
    for(int i=0; i<flen; i++)
    {
      if( f[i]->issquare(x) ) 
        os << " @"<< setw(3) << f[i]->m();
      else
        os << "     ";
    }
    os << endl;
  }

  FilterList() { flen=0; f=NULL; numsq=0; mprod=1; }
  ~FilterList() { if(f!=NULL) delete [] f; }

  void build(int len, const int32_t modlist[], int64_t multiplier=1)
  {
    if(f!=NULL) delete [] f;
    flen=len;
    f = new FilterP[flen];
    numsq=1;
    mprod=1;
    for(int i=0; i<flen; i++)
    {
      f[i]= new Filter(modlist[i],multiplier%modlist[i]);
      numsq*=f[i]->count();
      mprod*=f[i]->m();
    }
  }

  void build(int Plo, int Phi, int64_t multiplier=1)
  {
    if(f!=NULL) delete [] f;
    int start, stop;
    Primelist P(Phi);
    stop=P.length()-1;
    for(start=1; P[start]<Plo; start++) ;
    flen=stop-start+1;
    f = new FilterP[flen];
    numsq=1;
    mprod=1;
    for(int i=0; i<flen; i++)
    {
      f[i]= new Filter(P[start+i],multiplier%P[start+i]);
      numsq*=f[i]->count();
      mprod*=f[i]->m();
    }
  }

  void rebuild(bigint mult, bigint shift=0)
  {
    for(int i=0; i<flen; i++)
    {
      f[i]->rebuild(mult,shift);
    }
  }

  void dojumps(int64_t inputmodulus=1)
  {
    f[0]->dojumps(inputmodulus);
    for(int i=1; i<flen; i++)
      f[i]->dojumps( f[i-1]->size() );
  }

  void print(ostream & os) const
  {
    for(int i=0; i<flen; i++) { f[i]->print(os); os<<endl; } 
    os << "Total squares=" << count();
    os << " Total modulus=" << m();
    os << " Total size=" << size();
    os << " Total ratio=" << ratio() << endl;
  }

  void printcounters(ostream &os)
    { Filter::printcounters(os); }
};

#endif
