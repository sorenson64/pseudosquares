
#include <iostream>
#include <iomanip>
#include <math.h>

using namespace std;



#include "Primelist.h"
#include "bigint.h"

const int p[] = 
  { 2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97 };
const int plen=25;

const int parmod=5*13*17*41;

int main()
{
  Primelist P(1000);
  double logprod=0;
  for(int i=0; P[i]<=400; i++)
    logprod += log(P[i]);
  cout << logprod/log(2) << endl;
  return 0;
}

