// The contracts of a friend defined in a class template, checked by the
// caller: the template arguments they name must be substituted, also when
// constant folding needs the check before the friend is instantiated.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-client-check=all -fcontract-evaluation-semantic=observe -O2" }

#include <contracts>

int violations;

void
handle_contract_violation (const std::contracts::contract_violation &)
{
  ++violations;
}

struct number { unsigned long limb[2]{}; };

template <class T, number Prime>
struct field
{
  static constexpr number prime = Prime;
  T v;

  friend constexpr T root (field &r, const field &u)
    pre (Prime.limb[0] % 4 == 3)
    pre (prime.limb[1] == 0 && u.v > T (0))
    post (x: x % Prime.limb[0] != 0)
  { r = u; return u.v; }

  // Names no template parameter.
  friend constexpr int plain (const field &, int x) pre (x > 0) { return x; }
};

using good = field<unsigned long, number{{7}}>;
using bad = field<unsigned long, number{{5}}>;

int
main ()
{
  good g{ 3 }, r;
  if (root (r, g) != 3 || violations != 0)
    __builtin_abort ();

  // Prime is 5: the first precondition fails, in the caller and the callee.
  bad b{ 3 }, s;
  if (root (s, b) != 3 || violations != 2)
    __builtin_abort ();

  // The result is a multiple of Prime: the postcondition fails.
  violations = 0;
  good m{ 14 };
  if (root (r, m) != 14 || violations != 2)
    __builtin_abort ();

  violations = 0;
  if (plain (g, 1) != 1 || violations != 0)
    __builtin_abort ();
  if (plain (g, 0) != 0 || violations != 2)
    __builtin_abort ();
}
