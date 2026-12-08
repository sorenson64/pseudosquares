#include <fstream>
#include <iostream>

#define PARALLEL

using namespace std;

#ifdef PARALLEL
#include "mpi.h"
#endif

#include "Filter.h"
#include "Extrudepar.h"

const char savefileformat[]="/data/jsorenso/pss/%2.2d.save";
char savefile[80];
const char outfileformat[]="/data/jsorenso/pss/%2.2d.out";
char outfile[80];
const char configfile[]="/data/jsorenso/pss/config";

ofstream out;

void makefilenames(int id)
{
  sprintf(savefile,savefileformat,id);
  sprintf(outfile,outfileformat,id);
}

void checkpoint(int parcnt, int savecnt)
{
  ofstream save(savefile);
  save << parcnt << endl;
  save << savecnt << endl;
  save.close();
  out << "** Checkpoint: parcnt="<<parcnt<<" savecnt="<<savecnt<<" **\n";
  out.flush();
}

void loadpoint(int &parcnt, int &savecnt)
{
  parcnt=savecnt=0;
  ifstream save(savefile);
  if(!save) // file open failed
    checkpoint(0,0);
  else
  {
    save >> parcnt >> savecnt;
    save.close();
  }
}

/******************************************************************/

long parmod, savemod; // moduli for par and save filters (must not include 5)
int pgen, pfilter, pnote; // plimits for generating, filtering, and noting
bigint start; // lower bound for search
bigint bound; // bound for finding pssquares
int npmax; // maximum number of processors

void loadconfig(int id, int np)
{
  if(id==0)
  {
    ifstream config(configfile);
    config >> parmod >> savemod;
    config >> pgen >> pfilter >> pnote;
    config >> start;
    config >> bound;
    config >> npmax;
    config.close();
    if(np>npmax) cout << "Error: too many processes!  Terminating.\n";
//  cout<<" "<<parmod << " "<<savemod << " "<<pgen << " "<<pfilter << " "<<pnote
//      <<" "<<bound << " "<<npmax << endl;
  }
#ifdef PARALLEL
  MPI_Bcast(&parmod, 1, MPI_LONG, 0, MPI_COMM_WORLD);
  MPI_Bcast(&savemod, 1, MPI_LONG, 0, MPI_COMM_WORLD);
  MPI_Bcast(&pgen, 1, MPI_INT, 0, MPI_COMM_WORLD);
  MPI_Bcast(&pfilter, 1, MPI_INT, 0, MPI_COMM_WORLD);
  MPI_Bcast(&pnote, 1, MPI_INT, 0, MPI_COMM_WORLD);
  MPI_Bcast(&start, sizeof(bigint), MPI_CHAR, 0, MPI_COMM_WORLD);
  MPI_Bcast(&bound, sizeof(bigint), MPI_CHAR, 0, MPI_COMM_WORLD);
  MPI_Bcast(&npmax, 1, MPI_INT, 0, MPI_COMM_WORLD);
#endif
}

/******************************************************************/

int main(int argc, char* argv[])
{

  int id=0, np=1;
  int parcnt, savecnt;

#ifdef PARALLEL
  MPI_Status status;


  MPI_Init(&argc, &argv); // start up MPI
  // get id and np
  MPI_Comm_rank(MPI_COMM_WORLD, &id);
  MPI_Comm_size(MPI_COMM_WORLD, &np);
#endif

  makefilenames(id);
  loadconfig(id,np);
#ifdef PARALLEL
  if(npmax < np)  // just in case!
  {
    MPI_Finalize();
    exit(1); 
  }
#endif
//cout << outfile << endl;
  out.open(outfile,ios::app|ios::out); // file append mode
  if(!out) { cerr << id << ": Error - can't open "<<outfile<<endl; exit(1); }
  out << "** Restarting **\n";
  out.flush();
  loadpoint(parcnt,savecnt); // pick up where we left off

/*
  cout << id 
       << " "<<parmod << " "<<savemod << " "<<pgen << " "<<pfilter << " "<<pnote
       << " "<<bound << " "<<npmax << endl;
*/
  Extrude e(pgen,pfilter,pnote,parmod,savemod,checkpoint);
//  if(id==0) e.print(cout);
//  e.print(out);
//  out.flush();
  
  e.list(start,bound,-2,out,parcnt,savecnt,id,np,'\n');

  out.close();
#ifdef PARALLEL
  MPI_Finalize();
#endif
  return 0;
}
