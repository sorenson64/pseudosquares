// IntervalPrimes - generates all primes in an interval
//
// Use the following functions to do the job:
//
// IntervalPrimes P;
//
// void P.setstuff(long d, mpz_t n); -- sets the interval to [n,n+d]
// void P.setstuff(long d, char *n); -- same as above, only n is a string
//
//

#ifndef _IntervalPrimes
#define _IntervalPrimes

#include <gmp.h>
#include "Primelist.h"
#include "Bitvector.h"
#include "Wheel.h"

class IntervalPrimes
{
public:
  Wheel w;
  unsigned long tdlimit;
  Bitvector b;
  long delta;

  mpz_t tmp;
  mpz_t left, right;
  //const mpz_t & n=right;

  Primelist p;
  long plimit;

  // table of pseudo-squares
  struct pssentry { long prime; mpz_t ps; };
  const int pslen;
  pssentry *pss;

  // Computes the tdlim and plimit.
  void settdlimit() // assumes left, right, delta, pss[] are initialized.
  {
    double dr = mpz_get_d(right);
    double tdest = delta*log(dr);
    // handle small case...
    if(tdest*tdest>=dr)
      { tdlimit=(unsigned long)sqrt(dr); plimit=0; return; }
    // first guess...
    if( tdest <= 1ul<<30 ) tdlimit = (unsigned long)tdest;
    else tdlimit = 1ul<<30;
    // find the corresponding prime...
    int i;
    for(i=pslen-1; i>0; i--)
      if(mpz_get_d(pss[i].ps)*tdlimit<dr) break;
    plimit=pss[i].prime;

    mpz_t tmp;
    mpz_init(tmp);
    mpz_tdiv_q(tmp,right,pss[i].ps);
    tdlimit = 1+mpz_get_ui(tmp);
    if(((double)tdlimit)*((double)tdlimit)>=dr)
      { tdlimit=(unsigned long)sqrt(dr); plimit=0; }
    mpz_clear(tmp);

    /*
    cout << "Using " << tdlimit << " as the sieving limit,\n"
         << "Using " << plimit << " as the p-limit.\n"
         << "  delta*log(right)=" << (long) tdest << endl;
    */
  }

public:
  // Prints a sinble mpz_t variable to so
  void print(const mpz_t & x, ostream & os)
  {
    char s[ mpz_sizeinbase(x,10)+2 ];
    mpz_get_str(s,10,x);
    os << s;
  }

  IntervalPrimes() : pslen(49), b(), w(), p()
  {
    pss = new pssentry[pslen];
    w.build(2*3*5*7);
    delta=0; plimit=0; tdlimit=0;
    mpz_init(left); mpz_init(right); mpz_init(tmp);

    // This table is from page 421, table 16.3.1, Hugh Williams's book
    // Last 8 entries added from Woodings MS thesis, 2003, pp. 92-93
    int i=0;
    pss[i].prime=3;     mpz_init_set_ui(pss[i].ps,       73);
    pss[++i].prime=5;   mpz_init_set_ui(pss[i].ps,      241);
    pss[++i].prime=7;   mpz_init_set_ui(pss[i].ps,     1009);
    pss[++i].prime=11;  mpz_init_set_ui(pss[i].ps,     2641);
    pss[++i].prime=13;  mpz_init_set_ui(pss[i].ps,     8089);
    pss[++i].prime=17;  mpz_init_set_ui(pss[i].ps,    18001);
    pss[++i].prime=19;  mpz_init_set_ui(pss[i].ps,    53881);
    pss[++i].prime=23;  mpz_init_set_ui(pss[i].ps,    87481);
    pss[++i].prime=29;  mpz_init_set_ui(pss[i].ps,   117049);
    pss[++i].prime=31;  mpz_init_set_ui(pss[i].ps,   515761);
    pss[++i].prime=37;  mpz_init_set_ui(pss[i].ps,  1083289);
    pss[++i].prime=41;  mpz_init_set_ui(pss[i].ps,  3206641);
    pss[++i].prime=43;  mpz_init_set_ui(pss[i].ps,  3818929);
    pss[++i].prime=47;  mpz_init_set_ui(pss[i].ps,  9257329);
    pss[++i].prime=53;  mpz_init_set_ui(pss[i].ps, 22000801);
    pss[++i].prime=59;  mpz_init_set_ui(pss[i].ps, 48473881);
    pss[++i].prime=67;  mpz_init_set_ui(pss[i].ps,175244281);
    pss[++i].prime=71;  mpz_init_set_ui(pss[i].ps,427733329);
    pss[++i].prime=79;  mpz_init_set_ui(pss[i].ps,898716289);

    pss[++i].prime=83;  mpz_init_set_str(pss[i].ps,  "2 805 544 681",10);
    pss[++i].prime=101; mpz_init_set_str(pss[i].ps, "10 310 263 441",10);
    pss[++i].prime=103; mpz_init_set_str(pss[i].ps, "23 616 331 489",10);
    pss[++i].prime=107; mpz_init_set_str(pss[i].ps, "85 157 610 409",10);
    pss[++i].prime=113; mpz_init_set_str(pss[i].ps,"196 265 095 009",10);

    pss[++i].prime=131; mpz_init_set_str(pss[i].ps, "2 871 842 842 801",10);
    pss[++i].prime=149; mpz_init_set_str(pss[i].ps,"26 250 887 023 729",10);

    pss[++i].prime=157; mpz_init_set_str(pss[i].ps,"112 434 732 901 969",10);
    pss[++i].prime=173; mpz_init_set_str(pss[i].ps,"178 936 222 537 081",10);
    pss[++i].prime=181; mpz_init_set_str(pss[i].ps,"696 161 110 209 049",10);

    pss[++i].prime=193; 
      mpz_init_set_str(pss[i].ps, "2 854 909 648 103 881",10);
    pss[++i].prime=197; 
      mpz_init_set_str(pss[i].ps, "6 450 045 516 630 769",10);
    pss[++i].prime=211; 
      mpz_init_set_str(pss[i].ps,"11 641 399 247 947 921",10);

    pss[++i].prime=227; 
      mpz_init_set_str(pss[i].ps,"190 621 428 905 186 449",10);
    pss[++i].prime=229; 
      mpz_init_set_str(pss[i].ps,"196 640 148 121 928 601",10);

    pss[++i].prime=233; 
      mpz_init_set_str(pss[i].ps,   "712 624 335 095 093 521",10);
    pss[++i].prime=239; 
      mpz_init_set_str(pss[i].ps, "1 773 855 791 877 850 321",10);
    pss[++i].prime=241; 
      mpz_init_set_str(pss[i].ps, "2 327 687 064 124 474 441",10);
    pss[++i].prime=251; 
      mpz_init_set_str(pss[i].ps, "6 384 991 873 059 836 689",10);
    pss[++i].prime=257; 
      mpz_init_set_str(pss[i].ps, "8 019 204 661 305 419 761",10);
    pss[++i].prime=263; 
      mpz_init_set_str(pss[i].ps,"10 198 100 582 046 287 689",10);
    pss[++i].prime=277; 
      mpz_init_set_str(pss[i].ps,"69 848 288 320 900 186 969",10);

    pss[++i].prime=281; 
      mpz_init_set_str(pss[i].ps,  "208 936 365 799 044 975 961",10);
    pss[++i].prime=283; 
      mpz_init_set_str(pss[i].ps,  "533 552 663 339 828 203 681",10);
    pss[++i].prime=293; 
      mpz_init_set_str(pss[i].ps,  "936 664 079 266 714 697 089",10);
    pss[++i].prime=311; 
      mpz_init_set_str(pss[i].ps,"2 142 202 860 370 269 916 129",10);

    pss[++i].prime=331; 
      mpz_init_set_str(pss[i].ps, "13 649 154 491 558 298 803 281",10);
    pss[++i].prime=337; 
      mpz_init_set_str(pss[i].ps, "34 594 858 801 670 127 778 801",10);
    pss[++i].prime=347; 
      mpz_init_set_str(pss[i].ps, "99 492 945 930 479 213 334 049",10);
    pss[++i].prime=353; 
      mpz_init_set_str(pss[i].ps,"295 363 187 400 900 310 880 401",10);
  }
  ~IntervalPrimes() // desctructor
  {
    for(int i=0; i<pslen; i++) mpz_clear(pss[i].ps);
    delete [] pss;
    mpz_clear(left);
    mpz_clear(right);
    mpz_clear(tmp);
  }

  // sets the interval length delta and left endpoint (mpz_t).
  void setstuff(long deltain, const mpz_t & leftin)
  {
    delta=deltain;
    mpz_set(left,leftin);
    mpz_add_ui(right,left,delta-1);
    b.setsize(delta);
    b.setall();
    settdlimit();
    if(plimit<=10)
      p.find(10);
    else
      p.find(plimit);
  }
  // An easier way to call setstuff() above, with a string 2nd artgument
  inline void setstuff(long d, char *x, int base=10)
  {
    mpz_set_str(tmp,x,base);
    setstuff(d,tmp);
  }

  // Prints the pss table to os
  void printpss(ostream & os)
  {
    for(int i=0; i<pslen; i++)
      { cout << pss[i].prime << "\t"; print(pss[i].ps,cout); cout << endl; }
  }
  double getpss()
  {
    if(plimit==0) return 0;
    for(int i=0; i<pslen; i++)
      if(pss[i].prime==plimit) return mpz_get_d(pss[i].ps);
    return 0;
  }
  // Prints the integers still represented byi b[]
  void print(ostream & os)
  {
    for(int i=0; i<b.length(); i++)
      if(b[i])
      {
        mpz_add_ui(tmp,left,i);
        print(tmp,os);
        os << endl;
      }
  }


  void sieveby(unsigned long d)
  // sieves b[] by the integer d
  {
    // get a starting point
    unsigned long r = mpz_fdiv_ui(left,d);
    unsigned long start=0;
    if(r!=0) start=d-r;
    for(unsigned long i=start; i>=0 && i<b.length(); i+=d)
      b.clear(i);
  }
  void dosieve()
  // sieves by primes from p[], then by wheel-ints up to tdlimit
  {
    // first, by primes
    for(int i=0; i<p.length(); i++) sieveby(p[i]);
    // now by the rest
    for(unsigned long d=w.next(p.max()); d<=tdlimit; d=w.next(d)) sieveby(d);
  }

  int psstest(long pos)
  // performs the pseudosquare prime test on n=left+pos.
  // return 1 if prime or prime power, 0 otherwise
  // Does a base-2 test first.
  {
    // calculate n and the exponent=(n-1)/2
    mpz_t n; 
    mpz_init_set(n,left); mpz_add_ui(n,n,pos);
    mpz_t exponent;
    mpz_init_set(exponent,n);  mpz_sub_ui(exponent,exponent,1);
    mpz_tdiv_q_2exp(exponent,exponent,1); // 1 bit right shift

    // compute n mod 8
    long nmod8=mpz_getlimbn(n,0) % 8;

    int isprime=1;
    long negativeOneCount=0;

    for(int i=0; i<p.length(); i++)
    {
      // set the base
      mpz_set_ui(tmp,p[i]);
      // do the modular exponentiation
      mpz_powm(tmp,tmp,exponent,n);


      // see if we got +/- 1
      if(mpz_cmp_si(tmp,1)==0) // is it 1?
      {
        // make sure answer is correct if p[i]==2
        if(i==0 && nmod8==5) { isprime=0; break; }
      }
      else
      {
        mpz_add_ui(tmp,tmp,1);
        if(mpz_cmp(tmp,n)==0) // is it -1?
          { if(i>0) negativeOneCount++; }
        else { isprime=0; break; }
      }

    }

    mpz_clear(n);
    mpz_clear(exponent);
    return isprime && (nmod8!=1 || negativeOneCount>0 );
  }

  void psstestall()
  // Runs the PSS test on all integers left in b[]
  {
    if(plimit==0) return;
    for(long i=0; i<b.length(); i++)
      if(b[i])
        if(!psstest(i)) b.clear(i);
  }
};

#endif
