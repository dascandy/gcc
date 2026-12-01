// -ffast-contracts with P3097: a call through a pointer to member function
// made from a C-variadic virtual function assumes the function's
// postcondition, which the per-SIP thunk of the final overrider checks:
// the entry that the thunk's call reaches takes the SIP from the context
// the thunk passes.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <contracts>
#include <cstdlib>
#include <cstring>

void
handle_contract_violation (const std::contracts::contract_violation &v)
{
  if (std::strcmp (v.comment (), "r >= 0") == 0)
    std::exit (0);
  std::abort ();
}

struct B { virtual int f (int n, ...) pre (n >= 0) post (r: r >= 0); };
int B::f (int n, ...) { return n; }
struct D : B { int f (int n, ...) override { return n == 9 ? -1 : n; } };

__attribute__ ((noipa)) int
call (B *b, int (B::*p) (int, ...), int n)
{
  return (b->*p) (n, 1);
}

int
main ()
{
  D d;
  if (call (&d, &B::f, 2) != 2)
    __builtin_abort ();
  call (&d, &B::f, 9);
  return 1;
}
