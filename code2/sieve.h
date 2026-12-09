#ifndef _SIEVE
#define _SIEVE

#include "config.h"
#include "int.h"
#include "wheel.h"

struct Sieve
{
  smallint p;
  largeint multiplier;
  smallint mmodp;
  largeint offset;
  smallint omodp;
  bit issq[MAXSP];
};

struct Sieve s[MAXS];
const smallint slen=MAXS;

void sinit(smallint i, largeint m, largeint o)
// m = multiplier, o=offset so that issq[x] gives mx+o qr value
{
  s[i].p = P[ wlen+i+2 ];
  s[i].multiplier = m;
  s[i].offset = o;
  s[i].mmodp = m % s[i].p;
  s[i].omodp = o % s[i].p;

  smallint minv = inv(s[i].mmodp, s[i].p );
  smallint j,sq;
  for(j=0; j<s[i].p; j++) s[i].issq[j]=0;

  for(j=1; j<s[i].p; j++) 
  {
    sq = (j*j)%s[i].p;  // for squares mod p
    s[i].issq[ ( (sq-s[i].omodp+s[i].p) * minv )%s[i].p ]=1;
  }
}

void sInit(largeint m, largeint o)
{
  smallint i;
  for(i=0; i<slen; i++) sinit(i,m,o);
}

void sprint(smallint i)
{
  printf("Sieve for p=%hd, mult=%ld, offset=%ld\n",
    s[i].p, s[i].multiplier, s[i].offset);
  smallint j;
  for(j=0; j<s[i].p; j++) printf("%c",s[i].issq[j]+'0');
  printf("\n\n");
}

void sPrint()
{
  smallint i;
  for(i=0; i<slen; i++) sprint(i);
}

int spass(smallint x)
{
  smallint i;
  for(i=0; i<slen; i++)
    if(x<w[i].p) // use mod only when needed
      { if(!s[i].issq[x]) return 0; }
    else
      { if(!s[i].issq[x % s[i].p]) return 0; }
  return !issquare(x*wM+s[0].offset);
}

#endif
