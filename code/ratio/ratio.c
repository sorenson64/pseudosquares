#include <iostream>
#include <gmp.h>
#include <math.h>

using namespace std;

void print(const mpz_t & x, ostream & os)
{
  char s[ mpz_sizeinbase(x,10)+2 ];
  mpz_get_str(s,10,x);
  os << s;
}

int main()
{
#include "pss.h"
#include "psc.h"

  double ratmin=200, ratmax=0;
  double ratsum=0;

  for(i=10; i<pclen; i++)
  {
    if(psc[i].prime==0) break;
    if(pss[i].prime==0) break;
    double psd = mpz_get_d(pss[i].ps);
    double pcd = mpz_get_d(psc[i].pc);
    double ratio = pow(pcd,2.0/3.0)/psd;

    cout << i << "\t " << psd << "\t" << pcd << "\t" << ratio <<
      "\t" << pow( pow(3.0,2.0/3.0)/2, i) << endl;
  }
}
