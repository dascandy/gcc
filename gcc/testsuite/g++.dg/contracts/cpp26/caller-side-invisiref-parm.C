// A caller-side check of a function with a parameter passed by invisible
// reference.  The wrapper's call of the function passes the parameter on
// as a thunk does, so it has to pass the reference, not the object: the
// object was passed by value, which neither the inliner (wrong code, the
// object read as the reference) nor expand_call (ICE in assign_temp) can
// do for such a type.  When the function was defined before the call that
// made the wrapper, genericization had already given the parameter its
// reference type, which the wrapper copied while the contracts it copies
// use the parameter as the object: folding a constexpr call in a
// predicate ICEd in cxx_eval_indirect_ref.
// { dg-do run { target c++26 } }
// { dg-additional-options "-O2 -fcontracts -fcontracts-client-check=all -fcontract-evaluation-semantic=enforce" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <string>

struct S
{
  long n;
  S (long n) : n (n) {}
  S (const S &o) : n (o.n) {}
  ~S () {}
  constexpr bool ok () const { return n != 0; }
};

static int npre, npost;
__attribute__ ((noipa)) static bool P (bool b) { ++npre; return b; }
__attribute__ ((noipa)) static bool Q (bool b) { ++npost; return b; }

// Defined before the calls.
int f (const S s) pre (P (s.ok ())) post (r : Q (r == s.n)) { return s.n; }

int g (std::string s) pre (P (!s.empty ())) { return (int) s.size (); }

__attribute__ ((noinline))
int h (S s) pre (P (s.n == 5)) { return s.n; }

// Defined after the calls.
int k (S s) pre (P (s.ok ()));
__attribute__ ((noinline)) int m (S s) pre (P (s.n == 6));

int
main ()
{
  if (f (3) != 3 || g ("ab") != 2 || h (5) != 5 || k (4) != 4 || m (6) != 6)
    __builtin_abort ();
  if (npre < 5 || npost < 1)
    __builtin_abort ();
}

int k (S s) pre (P (s.ok ())) { return s.n; }
int m (S s) pre (P (s.n == 6)) { return s.n; }
