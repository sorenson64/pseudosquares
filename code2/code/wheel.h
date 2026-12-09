#ifndef _WHEEL
#define _WHEEL

#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
#include "spoke.h"

using namespace std;

class Wheel
{
  public:
  Spoke *s;
  int nums;
  int64 m;
  int64 numsq;

//  const char savefile[]="savewheel.txt";
#define savefile "savewheel.txt"

  public:
  ~Wheel() { delete [] s; }

  void build(int size, const int16 p[])
  {
    nums=size;
    s=new Spoke[nums];
    m=24; numsq=1;
    for(int i=0; i<nums; i++)
      { s[i].init(p[i],m); m*=p[i]; numsq*=(p[i]-1)/2; }
  }

  void save()
  {
    ofstream f(savefile);
    f << nums << " \t";
    for(int i=0; i<nums; i++) f << s[i].p << " ";
    f << endl;

    for(int i=0; i<nums; i++)
    {
      f << s[i].val << " "
        << s[i].pos << " "
        << s[i].numsq << " "
        << s[i].numleft << " "
        << endl;
    }

    f.close();
  }

  void load()
  {
    ifstream f(savefile);
    int n;
    f >> n;
    if(n!=nums) // must allocate spokes
    {
      delete [] s;
      nums=n;
      s=new Spoke[nums];
    }
    m=24;
    int16 p;
    for(int i=0; i<nums; i++)
      { f >> p; s[i].init(p,m); m*=p; }
    for(int i=0; i<nums; i++)
    {
      f >> s[i].val >> s[i].pos >> s[i].numsq >> s[i].numleft;
    }
  }

  int64 first(int64 x)
  {
    for(int i=0; i<nums; i++)
      { x=s[i].first(x); }
    return x;
  }

  int64 next()
  {
    int i=nums-1;
    while(i>=0 && !s[i].hasNext()) i--;
    int64 x=s[i].next(); i++;
    for(; i<nums; i++) { x=s[i].first(x); }
    return x;
  }

  bool hasNext()
  {
    for(int i=nums-1; i>=0; i--)
      if(s[i].hasNext()) return true;
    return false;
  }

  void odometer(ostream &os)
  {
    for(int i=0; i<nums; i++)
      os << setw(3) << s[i].numleft;
    os << endl;
  }

};

#endif
