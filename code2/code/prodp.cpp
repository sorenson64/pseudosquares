#include <iostream>
#include "bigint.h"
#include "int.h"

using namespace std;

int main()
{
  bigint prod=24;
  bigint two64 = 1;
  two64 <<= 64;
  bigint ten25 = 100000;
  ten25 = ten25*ten25*ten25*ten25*ten25;

  for(int i=2; primes[i]<100; i++)
  {
    prod*=primes[i];
    cout << primes[i] << "\t" << prod << endl;
    if(primes[i]==47)
      cout << "2^64=\t" << two64 << endl;
    if(primes[i]==61)
      cout << "10^25=\t" << ten25 << endl;
  }

  return 0;
}

