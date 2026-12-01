// -ffast-contracts with P3097: the translation unit that emits D's vtable
// defines the SIP entries of D::f, which call D::f's va_list clone, which
// the translation unit that defines D::f defines, with D::f's linkage.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-additional-sources "fast-contracts-sip-variadic-multi-tu-2.cc" }

#include "fast-contracts-sip-variadic-multi-tu.h"

B::~B () {}
int A::h () { return a; }
int D::key () { return 0; }

__attribute__ ((noipa)) int call (B &b, int n, int x, int y) { return b.f (n, x, y); }

int
main ()
{
  D d;
  if (call (d, 2, 5, 6) != 11 + 3)
    __builtin_abort ();
}
