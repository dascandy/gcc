// -ffast-contracts with P3097: the per-SIP thunk of a function that
// overrides B::f assumes B::f's preconditions, which the call checked, so
// that where the function widens them, its own check of them folds away
// in the thunk; where it narrows them, the check stays.  Checked before
// the thunk is inlined into the SIP entry, whose dispatch also calls the
// function, checks included, for any other static interface pointer.
// { dg-do compile { target { c++26 && lp64 } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2 -fdump-tree-evrp" }

struct B { virtual int f (int x) pre (x > 0) post (r: r > 0); };
struct Wide : B { int f (int x) override pre (x > -5); };
struct Narrow : B { int f (int x) override pre (x > 10); };

inline int Wide::f (int x) { return x; }
inline int Narrow::f (int x) { return x; }

Wide *make_wide () { return new Wide; }
Narrow *make_narrow () { return new Narrow; }

// { dg-final { scan-tree-dump-not {;; Function [^\n]*\(_ZN4Wide1fEi\.sip\._ZN1B1fEi,[^\n]*\n(?:(?!;; Function)[^\n]*\n)*?[^\n]*__cxa_contract_violation_pre} "evrp" } }
// { dg-final { scan-tree-dump {;; Function [^\n]*\(_ZN6Narrow1fEi\.sip\._ZN1B1fEi,[^\n]*\n(?:(?!;; Function)[^\n]*\n)*?[^\n]*__cxa_contract_violation_pre} "evrp" } }
