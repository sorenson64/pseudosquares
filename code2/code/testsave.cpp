#include <iostream>
#include "wheel.h"

using namespace std;

int main()
{
  Wheel w;
  const int16 *wp=primes+2; //={5,7,11,...};
  //const int16 wp[]={5,7,11,13,17, 19,23,29,31,37, 41,47};
  w.build(5, wp);

  // first with no saves into test1.out
  ofstream f1("test1.out"), f2("test2.out");
  f1 << w.first(1) << endl;
  while(w.hasNext()) f1 << w.next() << endl;
  f1.close();

  int count=1;
  f2 << w.first(1) << endl;
  while(w.hasNext()) 
  {
    if(count%100==0)
      { w.save(); w.load(); }
    f2 << w.next() << endl;
    count++;
  }
  f2.close();

  return 0;
}

