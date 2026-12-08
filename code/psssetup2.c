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
  //bigint bound=1000000000;
  //bound *= bound;
  //bound *= 11;  // should be 11*10^18
  bigint bound;
  bound = 120120;
  bound <<= 64;
  long parmod=7*17*31;
  long npmax = 3*8*16; // prod (p-1)/2 over primes in parmod
  long savemod=11*19;
  int pfilter=340;
  int pnote=400;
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

  ofstream config("/data/jsorenso/pss/config2");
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

