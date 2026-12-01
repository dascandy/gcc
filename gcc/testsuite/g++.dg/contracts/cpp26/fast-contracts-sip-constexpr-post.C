// -ffast-contracts with P3097: constant evaluation calls the final
// overrider directly rather than through its static interface pointer
// entry, so no per-SIP thunk checks the postconditions of the function a
// virtual call names; the wrapper of the virtual call, which at run time
// assumes them, checks them in constant evaluation instead.  Through a
// base two levels up, and through one with contract assertions of its own.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B
{
  constexpr virtual int f (int x) const
    post (r: r > 0) // { dg-error "contract predicate is false in constant expression" }
  { return x; }
};

struct M : B
{
  constexpr int f (int x) const override
    post (r: r < 100) // { dg-error "contract predicate is false in constant expression" }
  { return x; }
};

struct D : M { constexpr int f (int x) const override { return x; } };

constexpr int call_b (const B &b, int x) { return b.f (x); }
constexpr int call_m (const M &m, int x) { return m.f (x); }

constexpr D d;
constexpr int a = call_b (d, -1);
constexpr int b = call_m (d, 200);
constexpr int ok = call_b (d, 1) + call_m (d, 1);

// D::f has an entry, through which the same calls go at run time.
int rt (const B &x, const M &y) { return x.f (1) + y.f (1); }
D dd;
