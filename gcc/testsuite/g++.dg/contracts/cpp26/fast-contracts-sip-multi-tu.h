// Shared by fast-contracts-sip-multi-tu.C and fast-contracts-sip-multi-tu-2.cc.

struct If { virtual int f (const int x) pre (x > 0) post (r: r > x) = 0; };
// Its vtable, and the SIP entry of K::f, are emitted with its key
// function, in the second translation unit.
struct K : If { int f (int x) override; virtual int g (int x); };
// Its vtable, and the SIP entry of J::f, in both.
struct J : If { int f (int x) override { return x + 2; } };

K *make_k ();
If *make_j ();
int call_if (If *i, int x);
