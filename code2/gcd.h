#ifndef _GCD
#define _GCD

#include "wheel.h"

smallint gcd(smallint x, smallint y)
{
  if(x<0) x= -x; if(y<0) y= -y;
  smallint r;
  while(y!=0) { r=x%y; x=y; y=r; }
  return x;
}

smallint extgcd(smallint a, smallint b, smallint *x, smallint *y)
{
  smallint ux=1,uy=0,vx=0,vy=1,u=a,v=b,r,rx,ry,q;
  smallint asign=1, bsign=1;
  if(a<0) { a=-a; asign=-1; }
  if(b<0) { b=-b; bsign=-1; }
  while(v>0)
  {
    q=u/v; r=u-q*v;
    rx=ux-q*vx; ux=vx; vx=rx;  ry=uy-q*vy; uy=vy; vy=ry; 
    u=v; v=r;
  }
  *x=asign*ux; *y=bsign*uy;
  return u;
}

// returns the inverse of x modulo m
smallint inv(largeint x, smallint m)
{
  smallint a,b,g;
  g=extgcd((smallint)(x%m),m,&a,&b);
  if(g!=1) return 0;
  if(a>0 && a<m) return a;
  if(a>0) return a%m;
  if(a>-m) return m+a;
  return m-((-a)%m);
}

#endif
