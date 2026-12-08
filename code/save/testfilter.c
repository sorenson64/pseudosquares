#include <fstream>

using namespace std;

#include "Extrude.h"


int main()
{
  //long long bound=12000000000000000ll;
  //long long bound=2000000000000000000ll;
  long long bound=12000000000000000ll;
  int plimit=192;
  int upperplimit=225;
  long psieve;

  ofstream f("testfilter-status.out");

  f << "Bound = " << (double) bound << endl;
  f << "Primes limit = " << plimit << endl;
  f << "Optimizing sieve...\n";

  Primelist P(1000);
  long long prod=4, cnt=1;
  P.reset();
  long p=2;
  while(prod<bound)
  {
    psieve=p;
    p=P.next();
    prod*=p; if(p>2) cnt*=(p-1)/2;
  //  cout << p << ": " << prod << " " << cnt << " " << prod/cnt<< endl;
  }
  f << "  Using sieve prime filter limit of " << psieve << endl;

  Extrude e(psieve,plimit,upperplimit);
  e.print(f);
  double x=e.estimate(bound);
  f << "Estimate: " << x << endl;
  f << "  that is " << x/1.06e11 * 1020 * 0.6 << " minutes\n";
  f << "       or " << x/1.06e11 * 1020  * 0.6/ 60 << " hours\n";
  f << "       or " << x/1.06e11 * 1020 * 0.6 / 60 / 24 << " days\n";
  f << "Expected yield: " << e.yield(bound) << endl;
  f.flush();
  e.list(1,bound,cout,'\n');
 // e.list(1000,10000,cout,'\n');
  cout << endl;
  f << "Actual: " << e.work << endl;
  f.close();
  return 0;
}
