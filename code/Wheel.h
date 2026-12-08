//  Class Wheel
//
//  This class supports static wheels as used in prime number sieves.
//  Here M denotes the size of the wheel, and k the index of the largest prime
//  where M=prod p_i (1<=i<=k).
//
//  Wheel record fields in position x (Wheel::Wheelrec)
//    int rp   -- 1 if gcd(x,M)=1, 0 otherwise
//    int dist -- let minimal y>x satisfy gcd(y,M)=1, then dist=y-x
//    int pos  -- the number of y<=x with gcd(y,M)=1, but only for rp==1
//    int inv  -- W[W[x].pos]==x for x<M, except W[0].pos==-1
//
//  Constructors:
//    Wheel W;               -- initializes W to be empty
//    Wheel W(long korsize); -- initializes W with k=korsize if korsize<10,
//                              or with M=korsize if korsize>=10
//  Standard functions:
//    void W.build(long korsize); -- initializes W as in constructor
//    const Wheelrec & W[int i];  -- returns wheel record for position i
//    long W.size();              -- returns M, the size of the wheel
//    int W.getk();               -- returns k
//    long W.phiM();              -- returns phi(M) (Euler's totient function)
//    int !W;                     -- returns true if build/constructor failed
//    long W.next(long i);        -- returns smallest j>i with gcd(j,M)=1
//    long W.makerp(long i);      -- returns smallest j>=i with gcd(j,M)=1
//    long W.prev(long i);        -- returns largest j<i with gcd(j,M)=1
//    long W.pos(long i);         -- returns #{ j<=i with gcd(j,M)=1 }
//    long W.inv(long j);         -- returns i with W.pos(i)=j
//  Output operator:
//    cout << W;                  -- prints the records W[i], 0<=i<M
//
//  Copy constructor and operator= are supported.

#ifndef _WHEEL
#define _WHEEL

#include <iomanip.h>
#include "Primelist.h"

class Wheel
{
  public:
    struct Wheelrec { int rp,dist,pos,inv; };
  private:
    Wheelrec *W;
    long M;
    int k;
    long phi;

  public:
    Wheel(): W(NULL), M(0), k(0) {};
    Wheel(long korsize): W(NULL), M(0), k(0) { build(korsize); }
    ~Wheel() { if(W!=NULL) delete[] W; }
    inline int operator!() const { return W==NULL; }

    inline const Wheelrec & operator[](int i) const { return W[i%M]; }
    inline long size() const { return M; }
    inline int getk() const { return k; }
    inline long phiM() const { return phi; }

    inline long next(long i) const { return i+long(W[i%M].dist); }
    inline long makerp(long i) const 
      { if(W[i%M].rp) return i; return next(i); }
    inline long prev(long i) const { return i-W[(M-(i%M))%M].dist; }
    inline long pos(long i) const { return phi*(i/M)+W[i%M].pos; }
    inline long inv(long i) const { return M*(i/phi)+W[i%phi].inv; }

    Wheel(const Wheel & x): W(NULL), M(0), k(0) { build(x.getk()); }
    const Wheel & operator=(const Wheel & x)
      { if(this != &x) build(x.getk()); return *this; }

    void build(long korsize)
    {
      Primelist P(20);

      //** First, figure out k and M
      if(korsize>=10) // must be M
      {
        korsize--;
        for(k=0;korsize>0;k++) korsize/=P[k];
      }
      else
        k=korsize;
      int i,dist=0,pos=1;
      for(M=1, i=0; i<k; i++) M*=P[i];

      //** Allocate array for W
      if(W!=NULL) delete[] W;
      W = new Wheelrec[M];
      if(W==NULL)
        { k=M=0; cerr<<"In Wheel::build(): insufficient memory.\n"; return; }
 
      //** Compute rp field
      for(i=0; i<M; i++) W[i].rp=1;
      for(i=0; i<k; i++)
        for(int q=0; q<M; q+=P[i]) W[q].rp=0; 

      //** Compute dist field
      W[M-1].dist=2;
      for(i=M-2; i>=0; i--)
        { W[i].dist= ++dist; if(W[i].rp) dist=0; }

      //** Compute pos and inv fields
      for(i=0; i<M; i++)
      {
        W[i].inv=0;
        if(W[i].rp) { W[pos].inv=i; W[i].pos=pos++; }
        else W[i].pos=0;
      }
      W[0].inv= -1;
      phi=W[M-1].pos;
    }
};

inline ostream & operator << (ostream & os, const Wheel & W)
{
  int i;
  os << "Wheel size=" << W.size() << " k=" << W.getk()
     << " phi(M)=" << W.phiM() << endl;
  for(i=0; i<W.size(); i++) {os << setw(3) << i; if(i%25==24) os<<endl; } 
  os << endl;
  for(i=0; i<W.size(); i++) {os <<setw(3)<< W[i].rp; if(i%25==24) os<<endl; }
  os << endl;
  for(i=0; i<W.size(); i++) {os <<setw(3)<< W[i].dist; if(i%25==24) os<<endl;} 
  os << endl;
  for(i=0; i<W.size(); i++) {os <<setw(3)<< W[i].pos; if(i%25==24) os<<endl; } 
  os << endl;
  for(i=0; i<=W.phiM(); i++) {os <<setw(3)<< W[i].inv; if(i%25==24) os<<endl; }
  os << endl;
  return os;
}

#endif
