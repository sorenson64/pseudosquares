#include <iostream>

using namespace std;

#include "FilterSmall.h"

typedef FilterSmall *FilterSmallp;

void process(uint64_t x)
{
  cout << setw(15) << x << "\t";
  cout << x%5 << "@5 ";
  cout << x%7 << "@7 ";
  cout << setw(2)<< x%11 << "@11 ";
  cout << setw(2)<< x%13 << "@13 ";
  cout << setw(2)<< x%17 << "@17 ";
  cout << endl;
}

void list(FilterSmallp *fa, int flen, int pos, uint64_t low, uint64_t high)
{
  uint64_t x; int cnt;
  FilterSmall &f = *(fa[pos]);
  if(pos+1==flen) // this is last filter
  {
    for( x=f.reset(low); x<=high; x=f.next()) 
      process(x);
  }
  else
  {
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      list(fa,flen,pos+1,x,high);
  }
}


int main()
{
  FilterSmallp *f;

  int flen=0;
  f = new FilterSmallp[5];

  f[flen]=new FilterSmall(5);
  f[flen++]->dojumps(24);
  f[flen]=new FilterSmall(7);
  f[flen]->dojumps(f[flen-1]->size());
  flen++;
  f[flen]=new FilterSmall(11);
  f[flen]->dojumps(f[flen-1]->size());
  flen++;
  f[flen]=new FilterSmall(13);
  f[flen]->dojumps(f[flen-1]->size());
  flen++;
  f[flen]=new FilterSmall(17);
  f[flen]->dojumps(f[flen-1]->size());
  flen++;

  list(f,flen,0,1,1000000);

  delete [] f;
  return 0;
}
