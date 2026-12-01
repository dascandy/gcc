// -ffast-contracts with P3097: virtual calls, which pass the static
// interface pointer, or zero, in the static chain, reach the final
// overrider with their arguments intact: through this-adjusting thunks,
// also with a virtual base, covariant thunks, by-value class arguments and
// results, virtual destructors, pointers to member functions, local
// classes, templates and C-variadic functions.  Constant evaluation is
// unaffected.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

#include <cstdarg>
#include <string>

struct S { std::string s; S (const char *p) : s (p) {} S (const S &o) : s (o.s) {} ~S () {} };

struct B
{
  virtual int f (const int x) pre (x > 0) post (r : r > x) { return x + 1; }
  virtual S name (S prefix) const { return S ((prefix.s + "B").c_str ()); }
  virtual B *self () { return this; }
  virtual int var (int n, ...) { va_list ap; va_start (ap, n); int s = 0; for (int i = 0; i < n; i++) s += va_arg (ap, int); va_end (ap); return s; }
  virtual ~B () {}
  int b = 1;
};
struct C { virtual int g (int x) { return x * 10; } virtual ~C () {} int c = 2; };
struct D : B, C
{
  int f (int x) override { return x + 2; }
  S name (S prefix) const override { return S ((prefix.s + "D").c_str ()); }
  D *self () override { return this; }
  int g (int x) override { return x * 100 + c; }
  int var (int n, ...) override { va_list ap; va_start (ap, n); int s = 1000; for (int i = 0; i < n; i++) s += va_arg (ap, int); va_end (ap); return s; }
  ~D () override { ++dtors; }
  static int dtors;
};
int D::dtors;

struct V { virtual int h (int a, int b) { return a - b; } int v = 3; };
struct W1 : virtual V { int w1 = 4; };
struct W2 : virtual V { int h (int a, int b) override { return a * b + v; } int w2 = 5; };
struct X : W1, W2 { int x = 6; };

namespace { struct L { virtual int k (int a) { return a + 7; } }; struct M : L { int k (int a) override { return a + 8; } }; }

template <typename T> struct TB { virtual T t (T a) { return a; } };
template <typename T> struct TD : TB<T> { T t (T a) override { return a + a; } };

struct CE { constexpr virtual int c (int a) const { return a + 1; } };
struct CD : CE { constexpr int c (int a) const override { return a + 2; } };
constexpr int ce (const CE &e) { return e.c (40); }
static_assert (ce (CD ()) == 42);

// A consteval virtual function has no entry; a constant evaluation through a
// covariant thunk calls the final overrider.
struct CA { consteval virtual int f () const { return 1; } int a = 0; };
struct CA2 : CA { consteval int f () const override { return 2; } };
constexpr CA2 ca2;
static_assert (static_cast<const CA &> (ca2).f () == 2);
struct CP { int p = 1; constexpr virtual ~CP () {} };
struct CQ { int q = 2; };
struct CR : CP, CQ { int r = 3; };
struct CVB { constexpr virtual const CQ *get () const { return nullptr; } };
struct CVD : CVB { CR obj; constexpr const CR *get () const override { return &obj; } };
constexpr int cov () { CVD d; const CVB &b = d; return b.get ()->q; }
static_assert (cov () == 2);

[[gnu::noipa]] int call_f (B *b, int x) { return b->f (x); }
[[gnu::noipa]] std::string call_name (const B *b) { return b->name (S ("<")).s; }
[[gnu::noipa]] B *call_self (B *b) { return b->self (); }
[[gnu::noipa]] int call_var (B *b) { return b->var (3, 1, 2, 3); }
[[gnu::noipa]] int call_g (C *c, int x) { return c->g (x); }
[[gnu::noipa]] int call_h (V *v, int a, int b) { return v->h (a, b); }
[[gnu::noipa]] int call_k (L *l, int a) { return l->k (a); }
[[gnu::noipa]] long call_t (TB<long> *t, long a) { return t->t (a); }
[[gnu::noipa]] int call_pmf (B *b, int (B::*p) (int), int x) { return (b->*p) (x); }
[[gnu::noipa]] int call_pmfc (C *c, int (C::*p) (int), int x) { return (c->*p) (x); }
[[gnu::noipa]] int call_pmfv (B *b, int (B::*p) (int, ...)) { return (b->*p) (2, 5, 6); }
[[gnu::noipa]] void del (B *b) { delete b; }
[[gnu::noipa]] void delc (C *c) { delete c; }
[[gnu::noipa]] int call_ce (const CE *e, int a) { return e->c (a); }
[[gnu::noipa]] int call_get (const CVB *b) { return b->get ()->q; }

int main ()
{
  D *d = new D;
  if (call_f (d, 1) != 3) __builtin_abort ();
  if (call_name (d) != "<D") __builtin_abort ();
  if (call_self (d) != static_cast<B *> (d)) __builtin_abort ();
  if (call_var (d) != 1006) __builtin_abort ();
  if (call_g (d, 3) != 302) __builtin_abort ();
  if (call_pmf (d, &B::f, 5) != 7) __builtin_abort ();
  if (call_pmfc (d, &C::g, 4) != 402) __builtin_abort ();
  if (call_pmfv (d, &B::var) != 1011) __builtin_abort ();
  X x;
  if (call_h (static_cast<W1 *> (&x), 6, 7) != 45) __builtin_abort ();
  M m;
  if (call_k (&m, 1) != 9) __builtin_abort ();
  TD<long> td;
  if (call_t (&td, 21) != 42) __builtin_abort ();
  CD cd;
  if (call_ce (&cd, 1) != 3) __builtin_abort ();
  CVD cvd;
  if (call_get (&cvd) != 2) __builtin_abort ();
  del (d);
  if (D::dtors != 1) __builtin_abort ();
  delc (new D);
  if (D::dtors != 2) __builtin_abort ();
  B b;
  if (call_f (&b, 1) != 2) __builtin_abort ();
  if (call_name (&b) != "<B") __builtin_abort ();
  return 0;
}
