#include <iostream>
#include <math.h>

using namespace std;

double cube(int n)
{
  double x = 1.2 * pow(3,n) * pow( log(2*n*log(n)), 2);
  return pow(x,2.0/3.0);
}

double square(int n)
{
  return 45* pow(2,n) * log( n*log(n) );
}

int main()
{
  int n=20;
  while(cube(n)<square(n))
  {
    cout << n <<"\t"<< square(n) <<"\t"<< cube(n) << endl;
    n++;
  }
  cout << n <<"\t"<< square(n) <<"\t"<< cube(n) << endl;

  return 0;
}
