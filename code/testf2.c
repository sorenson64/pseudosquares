#include <iostream>

using namespace std;

#include "Filter.h"
#include "Timer.h"


int main()
{
  Filter f(7*13*31);

  Timer T;

  T.reset();

  f.dojumps(24);
  f.dojumps2();

return 0;

  bigint x=1;

  bigint bound=10000000000ll;

/*
  f.reset(x);
  cout << x << endl;

  while(x<=bound)
  {
    x=x+f.jump(x);
    cout << x<<"\t"<<f.next() << endl;
  }
*/

  T.start();

  x=1;
  while(x<=bound)
  {
    x=x+f.jump(x);
  }

  T.stop();
  cout << "Old way: "  << T << "\t" << x<< endl;

  T.start();
  f.reset(1);
  while((x=f.next()) < bound);
  T.stop();
  cout << "New way: "  << T << "\t" << x<< endl;

  return 0;
}
