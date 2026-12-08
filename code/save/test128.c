#include <iostream>
#include <iomanip>

using namespace std;

#include "bigint.h"

int main()
{
  bigint x;
  //long long x;
  x=1;
  int i=1;
  while(x>0) { cout<< setw(2) << i <<" " << setw(40)<<x << endl; x=2*x+1; i++; }
  return 0;
}

