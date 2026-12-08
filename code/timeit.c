#include <iostream>
using namespace std;
#include "bigint.h"
#include "Timer.h"

// This program times 128-bit divisions and compares them to
// memory access times.

int main()
{

  Timer t;
  const long howmany=(long)1e7;

  bigint x=1;
  x <<= 80; // so x=2^80
  long m = 1;
  m <<= 30;
  m += 1234567; // a pseudo-random m;
  long y;

  t.reset();
  t.start();
  for(int i=0; i<howmany; i++) // 1 billion times;
  {
    y = x%m;
    x = x+y;
  }
  t.stop();
  cout << x << endl;
  cout << t.elapsed()/howmany << " seconds per bigint mod opn roughly\n";

  t.reset();
  const int hugearray = (int)1e8;
  const int jump = (int)1e6+3;
  bigint *A = new bigint[hugearray];
  for(int i=0; i<hugearray; i++) A[i]=(i+jump+3)%hugearray;
  t.start();
  long z=1;
  for(int i=0; i<howmany; i++)
    z=A[z];
  t.stop();
  cout << z << endl;
  cout << t.elapsed()/howmany << " seconds per huge arr. lookup roughly\n";
//  delete [] A;

  t.reset();
  t.start();
  z=0;
  for(int i=0; i<howmany; i++)
    z=z+A[j];
  t.stop();
  cout << z << endl;
  cout << t.elapsed()/howmany << " seconds per seq. huge arr. lookup roughly\n";
  delete [] A;

  t.reset();
  const int smallarray = (int)1e5;
  const int smalljump = (int)1e3;
  A = new bigint[smallarray];
  for(int i=0; i<smallarray; i++) A[i]=(i+smalljump+3)%smallarray;
  t.start();
  z=1;
  for(int i=0; i<howmany; i++)
    z=A[z];
  t.stop();
  cout << z << endl;
  cout << t.elapsed()/howmany << " seconds per small arr. lookup roughly\n";
  delete [] A;
  
  return 0;
}
