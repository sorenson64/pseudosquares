#ifndef _CONFIG
#define _CONFIG

#include<fstream>
#include<cstring>
using namespace std;


#ifdef MAXIMIZE
const int32 skiplist=11*43*59;
// primes for wheel
//const int16 wp[]={5,7,11,13,17, 19,23,29,31,37, 41,43,47,51,53,  59,61};
const int16 wp[]={5,7,   13,17, 19,23,29,31,37, 41,   47,51,53,    61};
const int wpnumprimes=14;
const int sievestart=62;
const int legend=350;

const bigint limit=(bigint) 1e26; //1000000000000000000l;
#else

#define DO1989

#ifdef DO1989
// 1989 results

const int32 skiplist=41*43*47*53;
const int16 wp[]={5,7,11,13,17, 19,23,29,31,37, 41,43,47,53,59,  61,67};
const int wpnumprimes=10;
/*
8 primes: 25878772920 = 2.5e10
9 primes: 802241960520 = 8e11
10 primes: 29682952539240 = 2.9e13
*/
const int sievestart=54;
const int legend=225;

//const int64 limit=(long) 1.2e16; //1000000000000000000l;
// 712624335095093521 for 233
#else
 //1988 results

const int32 skiplist=31*37*41*43;
const int16 wp[]={5,7,11,13,17, 19,23,29,31,37, 41,43,47,53,59,  59,61};
const int wpnumprimes=8;
/*
8 primes: 25878772920 = 2.5e10
9 primes: 802241960520 = 8e11
10 primes: 29682952539240 = 2.9e13
*/
const int sievestart=44;
const int legend=155;

//const int64 limit=(long) 1e15; //1000000000000000000l;

#endif
#endif

#define sieveprimes 16

int32 kstart, kstop;
bigint limit;
bigint start, stop;
bool resume;
char suffix[25];
const char configfile[]="config.txt";

void config(Wheel &w)
{
  long double temp;
  ifstream config(configfile);

  while(config.get()!='=');
  config >> temp;
  start=(bigint)temp;
  limit=start;
  kstart=start/w.m;

  while(config.get()!='=');
  config >> temp;
  stop=(bigint)temp;
  kstop=stop/w.m+1;

  char astring[20];
  config >> astring;
  resume=( strcmp(astring,"resume")==0 );

  config >> suffix;

  config.close();
}

#endif
