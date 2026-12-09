#include "int.h"
#include "bigint.h"

using namespace std;

char *trace(bigint x)
{
  static char tmp[100];
  const int plim=60;
  for(int i=0; i<plim; i++) tmp[i]='0'; tmp[plim+1]=0;
  tmp[0]= (x%8==1)? '1' : '0';
  for(int i=1; i<plim; i++)
    tmp[i]= (legendre((x%primes[i]),primes[i]))==1?'1':'0';
  tmp[plim]=0;
  return tmp;
}

int main()
{
  do
  {
    bigint x;
    cin >> x;
    cout << x << "\t" << trace(x) << endl;
  }
  while(!cin.eof());
  return 0;
}
