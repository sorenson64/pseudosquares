#include <iostream>
#include <fstream>

using namespace std;

#include "bigint.h"
#include "Primelist.h"

int main()
{
  bigint start=1;

  //bigint bound=12000000000000000ll;
  //bigint bound=1000000000;
  bigint bound=(long) 1e9;
  bound *= bound;
  bound *= 11;  // should be 11*10^18
  bound = (long long) 12e15;
  long parmod=13*17; // use 7*17*31 to get 384 procs
  long npmax = 6*8; // prod (p-1)/2 over primes in parmod
  long savemod=11*19;
  int pfilter=130;
  int pnote=190;
  int pgen;

  Primelist P(1000);
  bigint prod=4, cnt=1;
  P.reset();
  long p=2;
  while(prod<bound)
  {
    pgen=p;
    p=P.next();
    prod*=p; if(p>2) cnt*=(p-1)/2;
  }

  ofstream config("/data/jsorenso/pss/config");
  config << parmod << " " << savemod << endl;;
  config << pgen << " " << pfilter << " " << pnote << endl;;
  config << start << endl;
  config << bound << endl;
  config << npmax << endl;
  config.close();

  cout << "Maximum # of processors: " << npmax << endl;

  cout << "Configuration datafile written.\n";

  return 0;
}

