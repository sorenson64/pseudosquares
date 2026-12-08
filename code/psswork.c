#include <fstream>
#include <iostream>


using namespace std;

#include "Filter.h"
#include "Extrudepar.h"

const char configfile[]="/data/jsorenso/pss/config2";

void checkpoint(int parcnt, int savecnt)
{}


/******************************************************************/

long parmod, savemod; // moduli for par and save filters (must not include 5)
int pgen, pfilter, pnote; // plimits for generating, filtering, and noting
bigint start; // lower bound for search
bigint bound; // bound for finding pssquares
int npmax; // maximum number of processors

void loadconfig()
{
  ifstream config(configfile);
  config >> parmod >> savemod;
  config >> pgen >> pfilter >> pnote;
  config >> start;
  config >> bound;
  config >> npmax;
  config.close();
}

/******************************************************************/

int main(int argc, char* argv[])
{

  int np;
  int parcnt, savecnt;

  const double workrate = 63960.0*78.0/12.0; 
    // work done in one minute on one proc.

  loadconfig();

  Extrude e(pgen,pfilter,pnote,parmod,savemod,checkpoint);

  double work = e.estimate(bound-start);

  cout << "Work = " <<  work << endl;

  np=384;
  if(np>npmax) np=npmax;

  cout << "For " << np << " processes, that is " << work/np << " work per process.\n";

  double tottime = work/np /workrate;

  cout << "That is " << tottime << " minutes, or \n";
  cout << "        " << tottime/60 << " hours, or \n";
  cout << "        " << tottime/60/24 << " days of CPU time.\n";
  
  return 0;
}
