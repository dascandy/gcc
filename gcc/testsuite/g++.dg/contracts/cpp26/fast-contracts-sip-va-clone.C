// -ffast-contracts with P3097: a C-variadic virtual function has a va_list
// clone, named after it with ".va" appended, with its linkage: its
// parameters followed by a va_list, and a copy of its body in which each
// va_start is a va_copy of that va_list, so that the clone leaves the
// va_list as it was.  A static local is the same in the function and its
// clone.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }
// Declaring the clone by its assembler name names it twice, which LTO
// diagnoses.
// { dg-skip-if "names the clone twice" { *-*-* } { "-flto" } { "" } }

#include <cstdarg>

struct B { virtual int f (int n, ...) pre (n >= 0); };
int B::f (int n, ...)
{
  static int calls;
  ++calls;
  va_list ap;
  int s = 0;
  for (int pass = 0; pass < 2; ++pass)
    {
      va_start (ap, n);
      for (int i = 0; i < n; ++i)
	s += va_arg (ap, int);
      va_end (ap);
    }
  return s * 10 + calls;
}

// The clone, by its assembler name.
extern "C" int b_f_va (B *, int, va_list) __asm__ ("_ZN1B1fEiz.va");

__attribute__ ((noipa)) int
via_clone (B *b, int n, ...)
{
  va_list ap;
  va_start (ap, n);
  int r = b_f_va (b, n, ap);
  /* The clone copied AP, so it still starts at the first argument.  */
  if (va_arg (ap, int) != 1)
    __builtin_abort ();
  va_end (ap);
  return r;
}

int
main ()
{
  B b;
  if (via_clone (&b, 3, 1, 2, 3) != 121 || b.B::f (2, 1, 4) != 102
      || via_clone (&b, 1, 1) != 23)
    __builtin_abort ();
}
