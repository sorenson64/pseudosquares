#include <iostream.h>
#include "IntervalPrimes.h"
#include "Timer.h"

int main()
{
  Timer t;
  IntervalPrimes I;
  mpz_t left;
  mpz_init(left);

  for(int e=32; e<=33; e++)
  {
  mpz_set_ui(left,10);
  mpz_pow_ui(left,left,e);

  //I.setstuff(1000000,"1000 00000 00000 00000 00000 00000 00000");
  I.setstuff(1000000,left);
  cout << "$10^{" << e << "}$ & \n\t";
  t.reset();
  t.start();
  I.dosieve();
  t.stop();
  //cout << I.b;
  cout << I.b.count() << " & " << t.elapsed() << " & " << I.tdlimit << "&\n\t";
  //I.print(cout);
  t.reset();
  t.start();
  I.psstestall();
  t.stop();
  if(I.plimit==0)
  cout << I.b.count() << " &  0 & 0 & 0\\\\"<<endl;
  else
  cout << I.b.count() << " & " <<  t.elapsed() << " & " << I.plimit 
	  << " & " << I.getpss() << "\\\\"<<endl;
  //I.print(cout);
  }
  mpz_clear(left);
}
