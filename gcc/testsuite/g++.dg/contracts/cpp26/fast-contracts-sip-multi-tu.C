// -ffast-contracts with P3097: virtual calls in one translation unit reach,
// through their SIP entries, functions whose vtables and entries another
// translation unit emits, or both do.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-additional-sources "fast-contracts-sip-multi-tu-2.cc" }

#include "fast-contracts-sip-multi-tu.h"

[[gnu::noipa]] int call_k (K *k, int x) { return k->f (x) + k->g (x); }
[[gnu::noipa]] int via_if (If *i, int x) { return i->f (x); }

int
main ()
{
  K *k = make_k ();
  if (call_k (k, 2) != 10 || via_if (k, 3) != 6)
    __builtin_abort ();
  J j;
  if (call_if (&j, 1) != 3 || via_if (make_j (), 5) != 7)
    __builtin_abort ();
}
