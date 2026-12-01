// Second translation unit of fast-contracts-sip-variadic-multi-tu.C: it
// defines the C-variadic functions, and so their va_list clones.

#include <cstdarg>
#include "fast-contracts-sip-variadic-multi-tu.h"

int B::f (int n, ...) { return n; }
int D::f (int n, ...)
{
  va_list ap;
  va_start (ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg (ap, int);
  va_end (ap);
  return s + a;
}
