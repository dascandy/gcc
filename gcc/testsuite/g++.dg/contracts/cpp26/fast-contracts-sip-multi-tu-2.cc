// Second translation unit of fast-contracts-sip-multi-tu.C.

#include "fast-contracts-sip-multi-tu.h"

int K::f (int x) { return x * 2; }
int K::g (int x) { return x * 3; }
K *make_k () { return new K; }
If *make_j () { return new J; }
int call_if (If *i, int x) { return i->f (x); }
