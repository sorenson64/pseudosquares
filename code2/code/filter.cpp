#include "int.h"
#include "bigint.h"

using namespace std;

bool issquare(int64 x)
{
  bigint root=(int64) llround( sqrtl( (long double) x));
  return (root*root==x);
}

int main()
{
  do
  {
    int64 x;
    cin >> x;
    if(!issquare(x)) cout << x << endl;
  }
  while(!cin.eof());
  return 0;
}
