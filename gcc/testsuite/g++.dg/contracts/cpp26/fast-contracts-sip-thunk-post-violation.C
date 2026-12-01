// -ffast-contracts with P3097: a virtual call through B::f assumes B::f's
// postconditions, and the per-SIP thunk of D::f, which overrides it, checks
// them.  A call that names D::f does not check them.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <contracts>
#include <cstdlib>
#include <cstring>

#define EXPECTED "r > 5"

int stage;

void
handle_contract_violation (const std::contracts::contract_violation &v)
{
  if (stage == 1 && std::strcmp (v.comment (), EXPECTED) == 0)
    std::exit (0);
  std::abort ();
}

struct B { virtual int f (int x) pre (x > 0) post (r: r > 5); };
struct D : B { int f (int x) override pre (x > -5) post (r: r > 0); };
int B::f (int x) { return x + 10; }
int D::f (int x) { return x; }

__attribute__ ((noipa)) int via_b (B *b, int x) { return b->f (x); }
__attribute__ ((noipa)) int via_d (D *d, int x) { return d->f (x); }

int
main ()
{
  D d;
  via_d (&d, 3);
  stage = 1;
  via_b (&d, 3);
  return 1;
}
