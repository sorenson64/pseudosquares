
#include <iostream>
#include "Primelist.h"

using namespace std;

typedef int bigint_t __attribute__ ((__mode__ (__TI__)));

void print(bigint_t x, ostream & os = cout)
{
  if(x<10) { cout << ((int) x ); return; }
  print(x/10,os);
  cout << ( (int)(x%10));
}
ostream & operator<< (ostream & os, bigint_t x)
{
  print(x,os);
  return os;
}

int main()
{
  Primelist P(1000);
  bigint_t bound=120120;
  bound <<= 64; // so bound = 120120*2^64
  bigint_t prod=4, cnt=1;
  P.reset();
  while(prod<bound)
  {
    long p=P.next();
    prod*=p; if(p>2) cnt*=(p-1)/2;
    cout << p << ": " << prod << " " << cnt << " " << prod/cnt<< endl;
  }
  cout << bound << endl;
  return 0;
}





