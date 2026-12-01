// -ffast-contracts evaluates the predicate of an assumption it makes if
// each function the predicate calls is inline, const or pure, whatever
// the predicate's side effects: the caller-side wrapper's assumption of
// the postcondition and the precondition's at the postcheck entry point
// each evaluate such a predicate once more than the checks do.  A
// predicate that calls any other function is not evaluated: each is
// evaluated by its check alone.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -ffast-contracts -O2" }

static int npre, npost, nipre, nipost;
static bool P (bool b) { ++npre; return b; }
static bool Q (bool b) { ++npost; return b; }
inline bool IP (bool b) { ++nipre; return b; }
inline bool IQ (bool b) { ++nipost; return b; }

__attribute__ ((noipa)) int
f (int x) pre (P (x > 0)) post (r: Q (r > 0))
{
  return x;
}

__attribute__ ((noipa)) int
g (int x) pre (IP (x > 0)) post (r: IQ (r > 0))
{
  return x;
}

int
main ()
{
  f (1);
  g (1);
  if (npre != 1 || npost != 1 || nipre != 2 || nipost != 2)
    __builtin_abort ();
}
