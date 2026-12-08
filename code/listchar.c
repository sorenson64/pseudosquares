#include <fstream>
#include <iostream>

using namespace std;


#include "Primelist.h"
#include "Filter.h"



int main(int argc, char* argv[])
{

  int pmax;
  cout << "Enter prime limit: ";
  cin >> pmax;

  Primelist P(pmax);

  bigint x;
  cout << "Enter integer to test: ";
  cin >> x;

  cout << "Testing " << x << endl;

  cout << "Building filters..." << endl;

  typedef Filter *Filterp;
  Filterp *f= new Filterp[pmax];
  for(int i=2; i<P.length(); i++)
    f[i] = new Filter(P[i]);
  f[1] = new Filter(24);

  for(int j=1; j<P.length(); j++)
    if(f[j]->issquare(x)) cout << setw(4) << f[j]->m();
    else cout << "    ";
  cout << endl;
  for(int j=1; j<P.length(); j++)
    cout << setw(4) << (int)(x%(f[j]->m()));
  cout << endl;
  cout << "x mod 24 = " << x%24 << endl;

  return 0;
}
