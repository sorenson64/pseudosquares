#include<iostream>

using namespace std;

#include "Primelist.h"
#include <math.h>

int main()
{
  long n;
  cin >> n;
  int sqrtn = (int)sqrt(n);
  Primelist P(sqrtn);

  P.reset();
  int p;
  for(p=P.next(); ;p=P.next())
  {
    while(n%p==0) { cout << p <<" "; n=n/p; }
    if(p*p>n) break;
  }
  if(n>1) cout << n;
  cout << endl;
  return 0;
}
