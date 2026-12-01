// Second translation unit of p3097-pmf-multi-tu.C.

#include "p3097-pmf-multi-tu.h"

int (B::*other_tu ()) (int) { return &B::f; }
