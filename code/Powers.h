// Powers.h
//
// This class enumerates perfect powers.  It uses a skew heap.

#ifndef _powers
#define _powers

#include <gmp.h>
#include <iostream.h>
#include "Wheel.h"

class Powers
{
  // printing function for mpz's
  void print(const mpz_t & x, ostream & os)
  {
    char y[mpz_sizeinbase(x,10)+2];
    mpz_get_str(y,10,x);
    os << y;
  }

  // declarations for the heap
  struct node
  {
    mpz_t x;
    mpz_t base;
    long exponent;
    node *left, *right; // child pointers

    node() { mpz_init(x); mpz_init(base); left=right=NULL; exponent=0; }
    ~node() { mpz_clear(x); mpz_clear(base); }

    node(const mpz_t & xin, const mpz_t & bin, long expin)
    {
      mpz_init_set(x,xin);
      mpz_init_set(base,bin);
      exponent=expin;
      left=right=NULL;
    }

    inline int lessthan(node * p) { return (mpz_cmp(x,p->x)<0); }
    inline int equals(node * p) { return (mpz_cmp(x,p->x)==0); }
  };
  typedef node *nodeptr;
  nodeptr root;
  mpz_t last;

  nodeptr merge(nodeptr a, nodeptr b)
  {
    if(a==NULL) return b;
    if(b==NULL) return a;
    if(a->lessthan(b))
     { nodeptr tmp=a->right; a->right=a->left; a->left=merge(tmp,b); return a; }
    else
     { nodeptr tmp=b->right; b->right=b->left; b->left=merge(tmp,a); return b; }
  }

  void insert(const mpz_t & xin, const mpz_t & bin, long expin)
  {
    nodeptr p=new node(xin,bin,expin);
    root=merge(root,p);
  }
  inline void insert(nodeptr p) { root=merge(root,p); }

  void deletemin()
  {
    if(root==NULL) return;
    nodeptr tmp=root;
    root=merge(root->left,root->right);
    delete tmp;
  }

  Wheel w;

  inline long nextexp(long e)
  {
    if(e==2) return 3;
    if(e==3 || e==5) return e+2;
    return w.next(e);
  }

  void destroyall(nodeptr r)
  {
    if(r==NULL) return;
    destroyall(r->left);
    destroyall(r->right);
    delete r;
  }

  void makeempty() { destroyall(root); root=NULL; }

  void printnode(nodeptr r, int level, ostream & os)
  {
    if(r==NULL) return;
    for(int i=0; i<level; i++) os << ' ';
    print(r->x,os); os<<"="; print(r->base,os); os<<"^"<<r->exponent<<endl;
    printnode(r->left,level+1,os);
    printnode(r->right,level+1,os);
  }

public:

  Powers() { root=NULL; w.build(2*3*5); mpz_init(last); }
  Powers(const mpz_t &n) { root=NULL; w.build(2*3*5); reset(n); mpz_init(last);}
  ~Powers() { makeempty(); }

  void reset(char *s)
  {
    mpz_t tmp;
    mpz_init_set_str(tmp,s,10);
    reset(tmp);
    mpz_clear(tmp);
  }

  void reset(const mpz_t & n)
  {
    makeempty();
    long log2n;
    nodeptr p;
    mpz_get_d_2exp(&log2n,n);
    long e;
    for(e=2; e<log2n; e=nextexp(e))
    {
      p=new node();
      p->exponent=e;
      if(!mpz_root(p->base,n,e)) mpz_add_ui(p->base,p->base,1);
      mpz_pow_ui(p->x,p->base,e);
      insert(p);
    }
    // now for base=2
    p=new node();
    mpz_init_set_ui(p->base,2);
    p->exponent=e; // e>=log2n here, from the loop
    mpz_pow_ui(p->x,p->base,p->exponent);
    insert(p);
  }

  void copynext(mpz_t & xout, mpz_t & bout, long & expout)
  {
    mpz_set(xout,root->x);
    mpz_set(bout,root->base);
    expout=root->exponent;
  }
  void copynext(mpz_t & xout) { mpz_set(xout,root->x); }

  void getnext(mpz_t & xout, mpz_t & bout, long & expout)
  {
    copynext(xout,bout,expout);
    deletemin(); 
    nodeptr p=new node();
    mpz_add_ui(p->base,bout,1);
    p->exponent=expout;
    mpz_pow_ui(p->x,p->base,expout);
    insert(p);
    if(mpz_cmp_ui(bout,2)==0)
    {
      p=new node();
      mpz_set_ui(p->base,2);
      p->exponent=nextexp(expout);
      mpz_pow_ui(p->x,p->base,p->exponent);
      insert(p);
    }
    if(mpz_cmp(last,xout)==0) // we already saw this one
      getnext(xout,bout,expout);
    mpz_set(last,xout);
  }

  void printall(ostream & os) { printnode(root,0,os); }
};

#endif
