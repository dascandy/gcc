// P3097: a call through a pointer to member function made from a virtual
// function, in constant evaluation, checks that function's contract
// assertions, as a virtual call does: the pointer points to the thunk
// (contract_pmf_thunk) through every conversion, whether it is a variable,
// a parameter or the constant itself.  A call that violates none of them is
// a constant expression, and pointers made from the same function compare
// equal.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=enforce" }

struct M { int pad = 0; };

// Through a variable: the precondition.
struct B1 { constexpr virtual int f (int x) const pre (x > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D1 : M, B1 { constexpr int f (int x) const override { return x; } };
constexpr D1 d1;
constexpr int (B1::*p1) (int) const = &B1::f;
constexpr int a1 = (d1.*p1) (0);

// Through a parameter: the postcondition.
struct B2 { constexpr virtual int f (int x) const post (r: r > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D2 : M, B2 { constexpr int f (int x) const override { return x - 10; } };
constexpr D2 d2;
constexpr int call2 (int (B2::*p) (int) const, int x) { return (d2.*p) (x); }
constexpr int a2 = call2 (&B2::f, 5);

// Through the constant itself.
struct B3 { constexpr virtual int f (int x) const pre (x > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D3 : M, B3 { constexpr int f (int x) const override { return x; } };
constexpr D3 d3;
constexpr int a3 = (d3.*&B3::f) (0);

// Through a pointer converted to a derived class.
struct B4 { constexpr virtual int f (int x) const pre (x > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D4 : M, B4 { constexpr int f (int x) const override { return x; } };
constexpr D4 d4;
constexpr int (D4::*p4) (int) const = &B4::f;
constexpr int a4 = (d4.*p4) (0);

// And back.
struct B5 { constexpr virtual int f (int x) const pre (x > 0) { return x; } }; // { dg-error "contract predicate is false in constant expression" }
struct D5 : M, B5 { constexpr int f (int x) const override { return x; } };
constexpr D5 d5;
constexpr int (D5::*p5) (int) const = &B5::f;
constexpr int (B5::*q5) (int) const = static_cast<int (B5::*) (int) const> (p5);
constexpr int a5 = (d5.*q5) (0);

// No violation.
struct B6 { constexpr virtual int f (int x) const pre (x > 0) post (r: r > 0) { return x; } };
struct D6 : M, B6 { constexpr int f (int x) const override { return x - 10; } };
constexpr D6 d6;
constexpr int (D6::*p6) (int) const = &B6::f;
static_assert ((d6.*p6) (15) == 5);
static_assert (p6 == &B6::f && p6 != nullptr);
