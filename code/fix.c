#include <iostream>
using namespace std;

#include "Filter.h"

#include "gcd.h"

int main()
{
  bigint i=inv(5,1108536);
  cout << i <<" "<< i*5 <<" " << (i*5)%1108536 << endl;
  return 0;

  Filter f(77);

  f.dojumps(24);
  f.print(cout);

  for(int i=1; i<10000; i+=24)
    if(f.issquare(i))
      cout << i << " " << i%77 << endl;
  return 0;
}
