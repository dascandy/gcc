// P3097: a call through a pointer to member function made from a consteval
// virtual function checks that function's contract assertions, as a
// virtual call does: the pointer points to the thunk (contract_pmf_thunk),
// which is an immediate function too.  Through a variable, and through a
// pointer converted to a derived class.  A call that violates none of them
// is a constant expression.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=enforce" }

struct M { int pad = 0; };

struct B1 { consteval virtual int f (int x) const pre (x > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D1 : M, B1 { consteval int f (int x) const override { return x; } };
constexpr D1 d1;
consteval int call1 (int x) { int (B1::*p) (int) const = &B1::f; return (d1.*p) (x); }
constexpr int a1 = call1 (0);

struct B2 { consteval virtual int f (int x) const post (r: r > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D2 : M, B2 { consteval int f (int x) const override { return x - 10; } };
constexpr D2 d2;
consteval int call2 (int x) { int (D2::*p) (int) const = &B2::f; return (d2.*p) (x); }
constexpr int a2 = call2 (5);

struct B3 { consteval virtual int f (int x) const pre (x > 0) post (r: r > 0) { return x; } };
struct D3 : M, B3 { consteval int f (int x) const override { return x - 10; } };
constexpr D3 d3;
consteval int call3 (int x) { int (B3::*p) (int) const = &B3::f; return (d3.*p) (x); }
static_assert (call3 (15) == 5);

// A pointer made from a consteval function cannot escape to run time, with
// the thunk as without it.
int (B3::*escape) (int) const = &B3::f; // { dg-error "taking address of an immediate function" }
