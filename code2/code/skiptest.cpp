#include<iostream>
#include "skip.h"
using namespace std;

int main()
{
  Skip s;
  s.init(5*7,1,24);

  for(int k=0; k<200; k++)
    if(s.issq[k%s.p]==1)
      cout << k << " " << 1+k*24 << endl;
  cout << endl;
  int k=0;
  while(k<200)
  {
    if(s.issq[k%s.p]==1)
      cout << k << " " << 1+k*24 << endl;
    k += s.gap[k%s.p];
  }
  return 0;
}

