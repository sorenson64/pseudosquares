
// Generates integers using the space-saving wheel
//

#ifndef _WHEEL
#define _WHEEL

#include<stdio.h>
#include<stdint.h>

#include "config.h"

#include "int.h"

struct Wheel
{
  smallint p; // this prime
  largeint M; // input modulus
  smallint cnt; // current position in arrays
  smallint hereidx;
  largeint hereval;
  bit issq[MAXP];
  smallint numsq; // # of squares mod p
  smallint gap[MAXP];
  largeint jump[MAXP];
  smallint jmodp[MAXP];
};

struct Wheel w[wlen]; // primes 5 and above
largeint wnumsq;
largeint wM;

const char wfile[]="wheel.save";

void wSave()
{
  FILE *fp = fopen(wfile,"w");

  fprintf(fp,"%lu\n",wnumsq);
  smallint i,j;
  for(i=0; i<wlen; i++)
  {
    fprintf(fp,"%d %lu %d %d %lu %d \n",
      w[i].p,w[i].M,w[i].cnt,w[i].hereidx,w[i].hereval,w[i].numsq);

    for(j=0; j<w[i].p; j++)
      fprintf(fp,"%d ",(int)w[i].issq[j]);
    fprintf(fp,"\n");

    for(j=0; j<w[i].p; j++)
      fprintf(fp,"%d ",w[i].gap[j]);
    fprintf(fp,"\n");

    for(j=0; j<w[i].p; j++)
      fprintf(fp,"%lu ",w[i].jump[j]);
    fprintf(fp,"\n");

    for(j=0; j<w[i].p; j++)
      fprintf(fp,"%d ",w[i].jmodp[j]);
    fprintf(fp,"\n\n");
  }

  fclose(fp);
}

void wLoad()
{
  FILE *fp = fopen(wfile,"r");

  fscanf(fp,"%lu",&wnumsq);
  smallint i,j,x;
  for(i=0; i<wlen; i++)
  {
    fscanf(fp,"%hd %lu %hd %hd %lu %hd",
      &w[i].p,&w[i].M,&w[i].cnt,&w[i].hereidx,&w[i].hereval,&w[i].numsq);

    for(j=0; j<w[i].p; j++)
      { fscanf(fp,"%hd ",&x); w[i].issq[j]=x; }

    for(j=0; j<w[i].p; j++)
      fscanf(fp,"%hd ",&w[i].gap[j]);

    for(j=0; j<w[i].p; j++)
      fscanf(fp,"%lu ",&w[i].jump[j]);

    for(j=0; j<w[i].p; j++)
      fscanf(fp,"%hd ",&w[i].jmodp[j]);
  }

  wM=w[wlen-1].M * w[wlen-1].p;

  fclose(fp);
}

void dosquares(smallint i)
{
  smallint j;
  for(j=0; j<w[i].p; j++)
    w[i].issq[j]=0;
  for(j=1; j<w[i].p; j++)
    w[i].issq[ (j*j)%w[i].p ]=1;
  w[i].numsq=0;
  for(j=1; j<w[i].p; j++)
    if(w[i].issq[j]) w[i].numsq++;
  w[i].cnt=0;
}

void dogaps(smallint i)
{
  smallint j;
  w[i].gap[0]=1;
  smallint g=1;
  for(j=w[i].p-1; j>0; j--)
  {
    g++; w[i].gap[j]=g;
    if(w[i].issq[j]) g=0;
  }
}

void dojumps(smallint i)
{
  smallint j,k;
  smallint temp[w[i].p]; // pos j holds j*M mod p
  smallint Mmodp = w[i].M % w[i].p;

  temp[0]=0;
  for(j=1; j<w[i].p; j++)
    temp[j] = (temp[j-1]+Mmodp)% w[i].p;

  for(j=0; j<w[i].p; j++)
    for(k=1; k<w[i].p; k++)
      if( w[i].issq[(j+temp[k])%w[i].p])
      {
        w[i].jump[j]=k*w[i].M;
        w[i].jmodp[j]=temp[k];
        break;
      }
}

void wInit()
{
  wnumsq=1;
  largeint m=24;
  smallint i;
  for(i=0; i<wlen; i++) 
  {
    w[i].p=P[i+2];
    w[i].M=m; m*=w[i].p;
    dosquares(i);
    wnumsq *= w[i].numsq;
    dogaps(i);
    dojumps(i);
  }
  wM=w[wlen-1].M * w[wlen-1].p;
}

void wPrint()
{
  smallint i,j;
  for(i=0; i<wlen; i++)
  {
    printf("w[%d]: p=%d, m=%ld, numsq=%d\n",i,w[i].p,w[i].M,w[i].numsq);
    for(j=0; j<w[i].p; j++)
      printf("%c",w[i].issq[j]+'0');
    printf("\n");
    for(j=0; j<w[i].p; j++)
      printf("%d",w[i].gap[j]);
    printf("\n");
    for(j=0; j<w[i].p; j++)
      printf("%ld(%d) ",w[i].jump[j],w[i].jmodp[j]);
    printf("\n\n");
  }
  printf("wM=%ld\n",wM);
}

largeint first(smallint i, largeint x)
{
  w[i].hereidx = x % w[i].p;
  w[i].hereval = x;
  if(! w[i].issq[ w[i].hereidx ] )
  {
    w[i].hereval += w[i].jump[ w[i].hereidx ];
    w[i].hereidx = (w[i].hereidx+ w[i].jmodp[ w[i].hereidx ])%w[i].p;
  }
  w[i].cnt=1;
  return w[i].hereval;
}

largeint wFirst(largeint x)
{
  largeint y=x;
  smallint i;
  for(i=0; i<wlen; i++)
    y=first(i,y);
  return y;
}

largeint next(smallint i)
{
  w[i].hereval += w[i].jump[ w[i].hereidx ];
  w[i].hereidx = (w[i].hereidx+ w[i].jmodp[ w[i].hereidx ])%w[i].p;
  w[i].cnt++;
  return w[i].hereval;
}

largeint wNext()
{
  smallint i=wlen-1;
  largeint x;
  while(i>=0 && w[i].cnt>=w[i].numsq) i--;
  x=next(i); i++;
  for(; i<wlen; i++) x=first(i,x);
  return x;
}

int wDone()
{
  smallint i;
  for(i=0; i<wlen; i++)
    if(w[i].cnt<w[i].numsq) return 0;
  return 1;
}

int wFillArray(largeint A[], int len)
{
  wSave();
  //wLoad();
  int i;
  for(i=0; i<len && !wDone(); i++)
    A[i]=wNext();
  return i;
}

int wFillArrayFirst(largeint A[], int len)
{
  A[0]=wFirst(1);
  return wFillArray(A+1,len-1);
}

#endif
