#include <fstream>
#include <iostream>
//#define PARALLEL

using namespace std;

#include "FilterList.h"
#include "Timer.h"

#ifdef PARALLEL
#include "mpi.h"
#endif

// these will be changed if we run in parallel
int id=0;
int np=1;

/******************************************************************/
// Configuration information

const int P[] // list of primes up to 100
  ={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
const int Plen=25;

const int32_t parmod = 5*13*17*41; // this is 45305
const int32_t parlen = 2*6*8*20;   // this is 1920

const int32_t savemod = 31;//*59*61;  // this is 111569
const int32_t savelen = 15;//*29*30;  // this is 13050

const int32_t nmodlist[] =
  { 24, parmod, savemod, 7, 11, 19, 23, 29 };
const int nmodlistlen=5;

const int parpos=1;
const int savepos=2;

const int32_t pmodlist[] =
  {19,23,29* 37*43*47,53,67,71, 73, 79, 83, 89, 97 };
const int pmodlistlen=3;
  //{ 67, 71, 73, 79, 37*43*47*53, 83, 89, 97 };
//const int pmodlistlen=5;

//const int32_t mpmod = 59*61*67;

bigint low=1, high=1;
//void setlowhigh() { low <<= 60; high <<= 70; }
void setlowhigh() { low = (bigint)1e14; high = (bigint)1e15; }

const int checklo=pmodlist[pmodlistlen], checkhi=120;
//const int checkslowlo=checkhi+1, checkslowhi=311;
//const int printlo=300, printhi=400;
const int checkslowlo=checkhi+1, checkslowhi=149;
const int printlo=150, printhi=190;
bigint tn;
bigint Mn,Mp;
long long countit=0;

FilterList Mneg, Mpos, check, checkslow, fprint;

long long counter=0;
long long counter2=0;

/******************************************************************/
// parallel and save file information

int32_t parcnt, savecnt;

// save file based on parcnt (assumes 9999 max)
//const char savefileformat[]="/data/jsorenso/pss/%4.4d.save";
const char savefileformat[]="pss/%4.4d.save";
char savefile[80];

// output file based on ID number (assumes 999 max)
//const char outfileformat[]="/data/jsorenso/pss/%3.3d.out";
const char outfileformat[]="pss/%3.3d.out";
char outfile[80];
ofstream out;

inline void makeoutfilename()
  { sprintf(outfile,outfileformat,(int)id); }

inline void makesavefilename()
  { sprintf(savefile,savefileformat,(int)parcnt); }

void checkpoint()
{
  makesavefilename();
  ofstream save(savefile);
  save << parcnt << endl;
  save << savecnt << endl;
  save.close();
  out << "** Checkpoint: parcnt="<<parcnt<<" savecnt="<<savecnt
      << " id="<<id<<" np="<<np<<" **\n";
  out.flush();
}

void loadpoint() // assumes parcnt is set
{
  savecnt=0;
  makesavefilename();
  ifstream save(savefile);
  if(!save) // file open failed
    { checkpoint(); return; } // resume with savecnt=0
  else
  {
    // open and read save file
    int parcnt2;
    save >> parcnt2 >> savecnt; // resume with this value for savecnt
    save.close();
    if(parcnt!=parcnt2) // check to make sure parcnt values match
      { out << "Error: parcnt="<<parcnt<<" parcnt2="<<parcnt2<< endl;
        out.flush(); exit(1); }
  }
}

/******************************************************************/
// listing functions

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
        fprint.qr(x,out);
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
    for( x=f.sreset(low); x<=high; x=f.snext()) 
      process2(x);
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
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      process1(x);
  }
  else if(pos==parpos) // handle parallel processing
  {
    for( x=f.reset(low),parcnt=0; parcnt<f.count(); x=f.next(),parcnt++)
      if(parcnt%np == id)
        list1(pos+1,x);
  }
  else if(pos==savepos) // handle saves/checkpoints
  {
    loadpoint();
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      if(cnt>=savecnt)
      {
        savecnt=cnt;
        checkpoint();
        list1(pos+1,x);
      }
  }
  else
  {
    for( x=f.reset(low),cnt=0; cnt<f.count(); x=f.next(),cnt++)
      list1(pos+1,x);
  }
}

/******************************************************************/

int main(int argc, char* argv[])
{
  setlowhigh();

#ifdef PARALLEL
  MPI_Status status;


  MPI_Init(&argc, &argv); // start up MPI
  // get id and np
  MPI_Comm_rank(MPI_COMM_WORLD, &id);
  MPI_Comm_size(MPI_COMM_WORLD, &np);
#endif

  if(parlen%np !=0)  // just in case!
  {
#ifdef PARALLEL
    MPI_Finalize();
#endif
    cerr << "np must divide " << parlen << endl;
    exit(1); 
  }

  makeoutfilename();
  out.open(outfile,ios::app|ios::out); // file append mode
  if(!out) { cerr << id << ": Error - can't open "<<outfile<<endl; exit(1); }
  out << "** Restarting **\n";
  out.flush();

/******************************************************************/

  Mneg.build(nmodlistlen,nmodlist,-1);
  Mpos.build(pmodlistlen,pmodlist);
  Mn=Mneg.m();
  Mp=Mpos.m();

  bigint Mninv = inv(Mn,Mp);
  bigint Mpinv = inv(Mp,Mn);

  Mneg.rebuild(-Mpinv);
  Mpos.rebuild(Mninv);

  Mneg.dojumps(1);
  Mneg.sbuild();
  Mpos.dojumps(1);
  Mpos.sbuild();
#ifndef PARALLEL
  cout << "==============\n";
  Mneg.print(cout);
  Mpos.print(cout);
  cout << "==============\n";
#endif


  check.build(checklo,checkhi);
  checkslow.build(checkslowlo,checkslowhi);
  fprint.build(printlo,printhi);
#ifndef PARALLEL
  check.print(cout);
  checkslow.print(cout);
  fprint.print(cout);
  cout << "==============\n";
#endif

/******************************************************************/

  Timer t;
  t.reset();
  t.start();

  list1(0,1); // uses Mneg

  t.stop();

  out << "Time elapsed: " << t.elapsed() << endl;
  out << "Time per Mneg square: " << t.elapsed()/Mneg.count() << endl;

  out.close();
#ifdef PARALLEL
  MPI_Finalize();
#else
  Mneg.printcounters(cout);
#endif
  return 0;
}
