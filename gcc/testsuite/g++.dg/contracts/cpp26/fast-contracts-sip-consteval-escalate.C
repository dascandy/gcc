// -ffast-contracts with P3097: an overrider of a function with contract
// assertions that is promoted to an immediate function (a constexpr member
// of a class template that calls a consteval function) has a static
// interface pointer entry, which then becomes an immediate function too,
// rather than taking the address of one; so do its per-SIP thunks.  A
// virtual call made in constant evaluation still checks the interface's
// postcondition.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

consteval int ce (int x) { return x; }

struct B
{
  constexpr virtual int f (int x) const
    pre (x > 0)
    post (r: r > 0) // { dg-error "contract predicate is false in constant expression" }
  { return x; }
};

template <class T>
struct D : B { constexpr int f (int x) const override { return ce (x) - 10; } };

constexpr D<int> d;
constexpr int g (const B &b, int x) { return b.f (x); }
constexpr int a = g (d, 5);
int rt (const B &b) { return b.f (3); }
D<int> dd;
