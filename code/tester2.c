#include <iostream.h>
#include "IntervalPrimes.h"
#include "Primelist.h"
#include "Timer.h"

int main()
{
  Timer t;
  long long count=0;
  long pmax=0;
  long delta=500;
  cout << "Delta: " << delta << endl;
  mpz_t left, n;
  mpz_init_set_ui(left,delta);
  mpz_init_set_str(n,"1 0000 00000",10);
  IntervalPrimes I;

  cout << "TD limit: " << I.tdlimit << endl;
  cout << "P limit: " << I.plimit << endl;

  t.start();
  // find primes up to delta
  Primelist P(delta);
  count += P.length();

  // loop over segments up to n
  while( mpz_cmp(left,n)<0 )
  {
    I.setstuff(delta,left);
    if(I.plimit>pmax) pmax=I.plimit;
    I.dosieve();
    I.psstestall();
    count += I.b.count();
    mpz_add_ui(left,left,delta);
    //cout << count << endl;
  }
  t.stop();
  cout << "Primes found: " << count << endl;
  cout << "Sieving time: " << t.elapsed() << endl;
  cout << "TD limit: " << I.tdlimit << endl;
  cout << "P limit: " << I.plimit << " " << pmax << endl;
}
