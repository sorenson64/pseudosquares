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
  int i;
#include "psc.h"

  double ratmin=20000, ratmax=0;
  double ratsum=0;

  for(i=10; i<pclen; i++)
  {
    if(psc[i].prime==0) break;
    double psd = mpz_get_d(psc[i].pc);
    double ratio = psd / ( pow(3,i) * pow(log(psc[i].prime),2) );
    ratmin = ratmin<ratio? ratmin : ratio;
    ratmax = ratmax>ratio? ratmax : ratio;
    ratsum+=ratio;

    cout << i << " &&& " << psc[i].prime << " &&& ";
    print(psc[i].pc,cout); cout << " &&& ";
    //cout << psd << "\t &";
    cout << setprecision(3)<< ratio << " \\\\";
    cout << endl;
  }
  cout << ratmin << " " << ratmax << endl;
  cout << ratsum/(i-10) << endl;
  

}
