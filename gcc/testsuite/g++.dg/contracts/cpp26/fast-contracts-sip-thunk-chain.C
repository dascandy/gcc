// -ffast-contracts with P3097: the static interface pointer reaches the SIP
// entry through the thunks between the vtable slot and the entry: a thunk
// that adjusts `this' by an offset found in the vtable, for a virtual
// base, and one that adjusts the result, for a covariant return.  The
// per-SIP thunk then checks the postconditions of the function the call
// named, and not for a call that names the overriding function.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <contracts>
#include <cstring>

struct violation { const char *comment; };

void
handle_contract_violation (const std::contracts::contract_violation &v)
{
  throw violation { v.comment () };
}

struct V { int v = 1; virtual int f (int x) post (r: r > 0); };
int V::f (int x) { return x; }
struct W : virtual V { int f (int x) override; };
int W::f (int x) { return x; }
struct X : W { int w = 2; };

struct A { int a = 7; };
struct Pad { int pad = 0; };
struct R : Pad, A { };
struct P { virtual A *g () post (r: r->a == 7); };
struct Q : P { R obj; R *g () override; };
A *P::g () { static A a; return &a; }
R *Q::g () { obj.a = 8; return &obj; }

__attribute__ ((noipa)) int via_v (V *p, int x) { return p->f (x); }
__attribute__ ((noipa)) int via_w (W *p, int x) { return p->f (x); }
__attribute__ ((noipa)) A *via_p (P *p) { return p->g (); }
__attribute__ ((noipa)) R *via_q (Q *p) { return p->g (); }

static bool
violates (const char *expected, void (*f) ())
{
  try
    {
      f ();
    }
  catch (violation &e)
    {
      return std::strcmp (e.comment, expected) == 0;
    }
  return false;
}

X x;
Q q;

int
main ()
{
  /* A call that names W::f or Q::g checks none of V::f's or P::g's.  */
  via_w (&x, -1);
  via_q (&q);
  if (!violates ("r > 0", [] { via_v (&x, -1); }))
    __builtin_abort ();
  if (!violates ("r->a == 7", [] { via_p (&q); }))
    __builtin_abort ();
}
