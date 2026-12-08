#include <iostream>
#include <iomanip>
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

  double ratmin=200, ratmax=0;
  double ratsum=0;

  for(int i=2; i<pslen; i++)
  {
    double psd = mpz_get_d(pss[i].ps);
    double ratio = psd / ( pow(2,i) * log(pss[i].prime) );
    ratmin = ratmin<ratio? ratmin : ratio;
    ratmax = ratmax>ratio? ratmax : ratio;
    ratsum+=ratio;

    cout << i << " &&& " << pss[i].prime << " &&& ";
    print(pss[i].ps,cout); cout << " &&& ";
    //cout << psd << "\t &";
    cout << setprecision(2) << fixed << ratio << " \\\\";
    cout << endl;
  }
  cout << ratmin << " " << ratmax << endl;
  cout << ratsum/(pslen-1) << endl;
  

}
