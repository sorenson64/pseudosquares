#include <iostream.h>
#include "Powers.h"

void print(const mpz_t & x)
{
  char y[mpz_sizeinbase(x,10)+2];
  mpz_get_str(y,10,x);
  cout << y;
}

int main()
{
  Powers p;
  p.reset("1 0000 00000 00000 00000 00000 00000");
  p.reset("1");
  cout << "Reset done.\n";
  p.printall(cout);
  mpz_t x; mpz_init(x);
  mpz_t base; mpz_init(base);
  long e;
  //while(1)
  for(int i=0; i<100; i++)
  {
    p.getnext(x,base,e);
    print(x); cout <<"="; print(base); cout << "^" << e << endl;
    //if(mpz_get_d(x)>1e10) break;
  }
  mpz_clear(x);
  mpz_clear(base);
  p.printall(cout);
}
