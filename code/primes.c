#include <iostream>
#include <stdio.h>

using namespace std;

#include "Primelist.h"

int main(int argc, char *argv[])
{
  int n;
  if(argc>0)
    sscanf(argv[1],"%d",&n);
  else
    cin >> n;

  Primelist P(n);

  int i;
  for(i=0; i<P.length(); i++)
    cout << P[i] << " ";
  cout << endl;
  cout << "Prime count = " << P.length() << endl;
  return 0;
}
