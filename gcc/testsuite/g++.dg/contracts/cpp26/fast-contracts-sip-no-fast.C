// Without -ffast-contracts, a call through a vtable passes no static
// interface pointer.
// { dg-do compile { target { c++26 && { x86_64-*-linux* && lp64 } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -O2" }

struct B { virtual int f (int x) pre (x > 0); virtual int h (int x); };

int call_f (B *b, int x) { return b->f (x); }
int call_h (B *b, int x) { return b->h (x); }

// { dg-final { scan-assembler-not {%r10} } }
