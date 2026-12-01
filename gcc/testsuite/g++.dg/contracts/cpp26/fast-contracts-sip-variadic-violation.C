// -ffast-contracts with P3097: a virtual call of a C-variadic function
// through a base other than the first, which assumes the function's
// postcondition, reaches the per-SIP thunk of the final overrider through
// its adjusting entry, which checks it.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <contracts>
#include <cstdarg>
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
struct A { int a = 7; virtual int h () { return a; } };
struct E : A, B
{
  int f (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    int x = va_arg (ap, int);
    va_end (ap);
    return x - a;
  }
};

__attribute__ ((noipa)) int call (B &b, int x) { return b.f (1, x); }

int
main ()
{
  E e;
  if (call (e, 10) != 3)
    __builtin_abort ();
  call (e, 1);
  return 1;
}
