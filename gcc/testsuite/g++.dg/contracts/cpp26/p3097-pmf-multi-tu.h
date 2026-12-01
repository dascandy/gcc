// Shared by p3097-pmf-multi-tu.C and p3097-pmf-multi-tu-2.cc.

struct B { virtual int f (int x) pre (x > 0); };
inline int B::f (int x) { return x; }

int (B::*other_tu ()) (int);
