// -ffast-contracts with P3097: a call through a pointer to member function
// made from a C-variadic virtual function reaches the final overrider, with
// the variadic arguments, through the thunk, which passes them in a
// va_list: when the final overrider is the function itself, overrides it,
// is in a base other than the first or overrides it from a virtual base,
// with arguments of floating-point type and arguments passed on the stack,
// through a pointer converted to a derived class, for a function without
// contracts, and through GCC's conversion to a pointer to function.
// { dg-do run { target c++26 } }
// The conversion to a pointer to function is an extension, so no -pedantic.
// { dg-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2 -Wno-pmf-conversions" }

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
struct D : B
{
  int f (int n, ...) override
  {
    va_list ap;
    va_start (ap, n);
    int s = 0;
    for (int i = 0; i < n; ++i)
      s += va_arg (ap, int);
    va_end (ap);
    return s * 10;
  }
};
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

typedef int (B::*BF) (int, ...);
BF global_bf = &B::f;
int (E::*global_ef) (int, ...) = &B::f;

__attribute__ ((noipa)) int
callb (B *b, BF p, int n, int x, int y)
{ return (b->*p) (n, x, y); }
__attribute__ ((noipa)) int
calle (E *e, int (E::*p) (int, ...))
{ return (e->*p) (2, 1.5, 2.5); }
__attribute__ ((noipa)) int
callmany (B *b, BF p)
{ return (b->*p) (10, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L, 10L); }
__attribute__ ((noipa)) int
callp (P *p, int (P::*m) (int, ...))
{ return (p->*m) (3, 40); }

int
main ()
{
  B b; D d; E e; W w; Q q;
  if (callb (&b, &B::f, 2, 3, 4) != 7 || callb (&d, global_bf, 2, 3, 4) != 70)
    __builtin_abort ();
  if (calle (&e, global_ef) != 4 + 7 || callb (&e, &B::f, 0, 0, 0) != 7)
    __builtin_abort ();
  if (callmany (&w, &B::f) != 60 || callp (&q, &P::g) != 43)
    __builtin_abort ();
  typedef int (*FP) (B *, int, ...);
  FP fp = (FP) &B::f;
  if (fp (&d, 1, 5) != 50)
    __builtin_abort ();
}
