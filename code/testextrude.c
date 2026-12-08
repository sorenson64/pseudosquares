#include <iostream.h>

#include "Extrude2.h"

int main()
{
  //long long bound=12000000000000000ll;
  //long long bound=2000000000000000000ll;
  long double bound=1e9; //1000000000ll; // 1 billion
  //long double bound=120120*pow(2,64);
  int plimit=240;
  //int plimit=40;
  long psieve;

  cout << "Bound = " << (double) bound << endl;
  cout << "Primes limit = " << plimit << endl;
  cout << "Optimizing sieve...\n";

  Primelist P(1000);
  //long long prod=4, cnt=1;
  long double prod=4, cnt=1;
  P.reset();
  long p=2;
  while(prod<bound)
  {
    psieve=p;
    p=P.next();
    prod*=p; if(p>2) cnt*=(p-1)/2;
    cout << p << ": " << prod << " " << cnt << " " << prod/cnt<< endl;
  }
  cout << "  Using sieve prime filter limit of " << psieve << endl;


  Extrude e(psieve,plimit);
  e.print(cout);
  double x=e.estimate(bound);
  cout << "Estimate: " << x << endl;
  cout << "  that is " << x/1.06e11 * 1020 << " minutes\n";
  cout << "       or " << x/1.06e11 * 1020 / 60 << " hours\n";
  cout << "       or " << x/1.06e11 * 1020 / 60 / 24 << " days\n";
  cout << bound * cnt/prod << endl;
  cout << bound * cnt/prod /(2e9*60*60*24) << " CPU days" << endl;
 // e.list(1,bound,cout,'\n');
 // e.list(1000,10000,cout,'\n');
  cout << endl;
  cout << "Actual: " << e.work << endl;
  return 0;
}
