
#include <iostream>
#include <iomanip>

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
  //bigint bound=120120;
  bigint bound=1;
  bound <<= 64; // so bound = 120120*2^64
  //bigint prod=4, cnt=1;
  bigint prod=8, cnt=1;
  P.reset();
  P.next(); // skip 2
  long p;
  while(prod<=bound)
  {
    p=P.next();
    if(parmod % p==0) continue;
    prod*=p; if(p>2) cnt*=(p-1)/2;
    cout << setw(4) << p << ":"
         << setw(25) << prod << setw(25) << cnt 
         << "\t" << prod/(1.0L*cnt)<< endl;
  }
  cout << "Bound=" << bound << endl;


  bound= 1;
  bound <<= (64+32);
  //prod=parmod; cnt=2*6*8*20;
  while(prod<=bound && p<97)
  {
    p=P.next();
    prod*=p; if(p>2) cnt*=(p-1)/2;
    cout << setw(4) << p << ":"
         << setw(25) << prod << setw(25) << cnt 
         << "\t" << prod/(1.0L*cnt)<< endl;
  }
  cout << setw(29) << (((bigint)1)<<64) << endl;
  cout << "Bound=" << bound << endl;
  return 0;
}

