// Shared by fast-contracts-sip-variadic-multi-tu.C and
// fast-contracts-sip-variadic-multi-tu-2.cc.

struct B { virtual int f (int n, ...) pre (n >= 0) post (r: r >= 0); virtual ~B (); };
struct A { int a = 3; virtual int h (); };
struct D : A, B { virtual int key (); int f (int n, ...) override; };
