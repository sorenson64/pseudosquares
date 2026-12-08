#include <fstream>
#include <iostream>


using namespace std;

#include "Filter.h"
#include "Extrudepar.h"

const char configfile[]="/data/jsorenso/pss/config";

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

  e.print(cout);

  cout << "Estimated total work: " << e.workestimate(bound-start) << endl;
  cout << "Estimated total work/48: " << e.workestimate(bound-start)/48 << endl;
  cout << "Estimated total yield: " << e.yieldestimate(bound-start) << endl;

  return 0;
}
