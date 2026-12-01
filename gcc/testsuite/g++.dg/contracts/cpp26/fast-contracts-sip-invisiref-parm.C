// -ffast-contracts with P3097: a static interface pointer entry, an
// adjusting entry and a per-SIP thunk of a function with a parameter
// passed by invisible reference pass it on as the reference, as a
// caller-side wrapper does (caller-side-invisiref-parm.C), and a per-SIP
// thunk of a function defined before the thunk is made copies the
// parameter as the object the contracts it copies use.  So does the
// thunk of a pointer to a C-variadic member function.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

#include <string>

struct S
{
  long n;
  S (long n) : n (n) {}
  S (const S &o) : n (o.n) {}
  ~S () {}
};

__attribute__ ((noipa)) static bool P (bool b) { return b; }

struct B
{
  virtual int f (std::string s) pre (P (!s.empty ())) post (r : r > 0)
  { return (int) s.size (); }
  virtual int g (S s) pre (P (s.n > 0)) { return (int) s.n; }
  virtual int v (S s, ...) pre (P (s.n > 0)) { return (int) s.n; }
};

struct O { virtual ~O () {} long pad = 0; };

// D's functions are reached from B through a this-adjusting thunk, or an
// adjusting entry for v, which is defined after the calls.
struct D : O, B
{
  int f (std::string s) override { return (int) s.size () + 1; }
  int g (S s) override pre (P (s.n > 0)) { return (int) s.n + 1; }
  int v (S s, ...) override;
};

__attribute__ ((noipa)) int
call (B &b)
{
  return b.f ("ab") + b.g (3) + b.v (4, 1);
}

__attribute__ ((noipa)) int
call_pmf (B &b, int (B::*pg) (S))
{
  return (b.*pg) (5);
}

__attribute__ ((noipa)) int
call_pmf_va (B &b, int (B::*pv) (S, ...))
{
  return (b.*pv) (7, 1);
}

int
main ()
{
  B b;
  D d;
  if (call (b) != 2 + 3 + 4 || call (d) != 3 + 4 + 5)
    __builtin_abort ();
  if (call_pmf (b, &B::g) != 5 || call_pmf (d, &B::g) != 6)
    __builtin_abort ();
  if (call_pmf_va (b, &B::v) != 7 || call_pmf_va (d, &B::v) != 8)
    __builtin_abort ();
}

int D::v (S s, ...) { return (int) s.n + 1; }
