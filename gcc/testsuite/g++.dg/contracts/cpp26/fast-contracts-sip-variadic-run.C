// -ffast-contracts with P3097: a virtual call of a C-variadic function
// reaches the final overrider through its SIP entry, which starts a
// va_list of the variadic arguments and passes it to the overrider's
// va_list clone: with arguments of floating-point type and arguments
// passed on the stack, through a base other than the first (an adjusting
// entry) and a virtual base, for a class template, an inline function and
// a class with internal linkage, and without contracts at all.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

#include <cstdarg>

struct B { virtual int f (int n, ...) pre (n >= 0) post (r: r >= 0); };
int B::f (int n, ...)
{
  va_list ap;
  va_start (ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg (ap, int);
  va_end (ap);
  return s;
}

struct D : B { int f (int n, ...) override; };
int D::f (int n, ...)
{
  va_list ap;
  va_start (ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg (ap, int);
  va_end (ap);
  return s * 1000;
}

struct A { int a = 7; virtual int h () { return a; } };
struct E : A, B
{
  int f (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    double s = 0;
    for (int i = 0; i < n; ++i)
      s += va_arg (ap, double);
    va_end (ap);
    return (int) s + a;
  }
};

struct V : virtual B
{
  int k = 5;
  int f (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    long s = 0;
    for (int i = 0; i < n; ++i)
      s += va_arg (ap, long);
    va_end (ap);
    return (int) s + k;
  }
};
struct W : V { };

template <class T>
struct TD : B
{
  int f (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    T s = 0;
    for (int i = 0; i < n; ++i)
      s += va_arg (ap, T);
    va_end (ap);
    return (int) s;
  }
};
namespace { struct L : B { int f (int n, ...) override { return n + 100; } }; }
struct I : B { inline int f (int n, ...) override; };
inline int I::f (int n, ...)
{
  va_list ap;
  va_start (ap, n);
  int x = va_arg (ap, int);
  va_end (ap);
  return x;
}

struct P { virtual int g (int n, ...); };
int P::g (int n, ...) { return n; }
struct Q : P
{
  int g (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    int s = va_arg (ap, int);
    va_end (ap);
    return s + n;
  }
};

__attribute__ ((noipa)) int call (B &b, int n, int x, int y) { return b.f (n, x, y); }
__attribute__ ((noipa)) int calld (B &b) { return b.f (2, 1.5, 2.5); }
__attribute__ ((noipa)) int callmany (B &b)
{ return b.f (10, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L, 10L); }
__attribute__ ((noipa)) int callg (P &p) { return p.g (3, 40); }

int
main ()
{
  B b; D d; E e; W w; TD<int> ti; TD<long> tl; L l; I i; Q q;
  if (call (b, 2, 3, 4) != 7)
    __builtin_abort ();
  if (call (d, 2, 3, 4) != 7000)
    __builtin_abort ();
  if (calld (e) != 4 + 7 || callmany (w) != 55 + 5)
    __builtin_abort ();
  if (call (ti, 2, 3, 4) != 7 || call (tl, 1, 9, 0) != 9
      || call (l, 1, 0, 0) != 101 || call (i, 1, 42, 0) != 42)
    __builtin_abort ();
  if (callg (q) != 43)
    __builtin_abort ();
}
