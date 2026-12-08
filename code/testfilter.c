#include <iostream>

using namespace std;

#include "FilterList.h"
#include "Timer.h"

long long counter=0;
long long counter2=0;

int P[] // list of primes up to 100
  ={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
int Plen=25;

//int modlist[] = {24,7,11,19,23,29,31,37,43,47,53,59,61};
int modlist[] = {24,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};
//int modlistlen = 12;
int modlistlen = 7;

const int32_t parmod = 5*13*17*41;
//const int32_t mpmod = 67*71*73*79;
const int32_t mpmod = 59*61*67;

//int pmodlist[]={59,61,67,71,79*83};
int pmodlist[]={23,29,31,37,41*43*47*53};
int pmodlistlen = 5;

Filter fpar;
FilterList Mneg;
FilterList Mpos;
FilterList check;
FilterList checkslow;
FilterList fprint;

bigint low=(bigint)1e14, high=(bigint)1e15;
const int checklo=pmodlist[pmodlistlen], checkhi=100;
const int checkslowlo=checkhi+1, checkslowhi=152;
const int printlo=153, printhi=192;
bigint tn;
bigint Mn,Mp;
long long countit=0;

void list2(int pos, int64_t low, int64_t high);

inline void process1(int64_t x)
{
  tn=x;
  countit=0;
  int64_t tplo = (int64_t)( (low + (1.0L*Mp)*tn)/Mn );
  int64_t tphi = (int64_t)( (high + (1.0L*Mp)*tn)/Mn )+1;
  //cout << "Proc1: tn="<<tn<<" tp lo="<<tplo<<" hi="<<tphi<<endl;
  check.rebuild(Mn, -Mp*tn);
  list2(0,tplo,tphi);
  //cout << "\t" << countit << endl;
}

inline void process2(int64_t tp)
{
  //bigint x = Mn*tp - Mp*tn;
  countit++;
  //cout << "  Proc2: tp="<<tp<<" tn="<<tn<<" x="<<x<<endl;
  //cout << "\t Mn="<<Mn<<" Mp="<<Mp<<endl;
  //if(check.issquare(x)) // make sure x is a square modulo rest of primes
  if(check.issquare(tp)) // make sure x is a square modulo rest of primes
  {
    bigint x = Mn*tp - Mp*tn;
    if(checkslow.issquare(x))
    {
      if(!square(x)) // make sure x is not actually a square
        fprint.qr(x,cout);
    }
  }
}

inline void process(FilterList& fl,int64_t x)
{

  counter++;
  counter2++;
  if(counter2==1000000000) 
  {
    counter2=0;
    cout << setw(18) << counter << endl;
    cout << setw(18) << x << ":";
    for(int i=0; i<fl.length(); i++)
      cout << setw(2)<< x%fl[i].m() << "@" << setw(2)<< fl[i].m() << " ";
    cout << endl;
  }
/*
*/
}

void list2(int pos, int64_t low, int64_t high)
{
  uint64_t x; int cnt;
  Filter &f = Mpos[pos];
  if(pos+1==Mpos.length()) // this is last filter
  {
    int thiscnt=0;
    for( x=f.reset(low); x<=high; x=f.next()) 
      { process2(x); thiscnt++; }
    //cout << "\t\t" << thiscnt << endl;
  }
  else
  {
    for( x=f.reset(low),cnt=0; cnt<f.count() && x<=high; x=f.next(),cnt++)
      list2(pos+1,x,high);
  }
}

void list1(int pos, int64_t low)
{
  int64_t x; int cnt;
  Filter &f = Mneg[pos];
  if(pos+1==Mneg.length()) // this is last filter
  {
    //for( x=f.reset(low); x<=high; x=f.next()) 
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      process1(x);
  }
  else
  {
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      list1(pos+1,x);
  }
}

int main()
{
  Mneg.build(modlistlen,modlist,-1);
  Mpos.build(pmodlistlen,pmodlist);
  Mn=Mneg.m();
  Mp=Mpos.m();

  bigint Mninv = inv(Mn,Mp);
  bigint Mpinv = inv(Mp,Mn);

  Mneg.rebuild(-Mpinv);
  Mpos.rebuild(Mninv);

  Mneg.dojumps(1);
  Mneg.print(cout);
  cout << "==============\n";
  Mpos.dojumps(1);
  Mpos.print(cout);


  //fpar.build(parmod);
  //fpar.dojumps(1);
  //Mpos.dojumps(fpar.size());



  //cout << "==============\n";

  //fpar.print(cout);

  cout << "==============\n";

  check.build(checklo,checkhi);
  check.print(cout);
  checkslow.build(checkslowlo,checkslowhi);
  checkslow.print(cout);
  fprint.build(printlo,printhi);
  fprint.print(cout);

  cout << "==============\n";


  Timer t;
  t.reset();
  t.start();

  list1(0,1); // uses Mneg

  t.stop();
  Mneg.printcounters(cout);

  cout << "Time elapsed: " << t.elapsed() << endl;
  cout << "Time per Mneg square: " << t.elapsed()/Mneg.count() << endl;
  return 0;
}
