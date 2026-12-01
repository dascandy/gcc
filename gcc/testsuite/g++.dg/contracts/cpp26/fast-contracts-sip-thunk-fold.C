// -ffast-contracts with P3097: a virtual call whose target is known calls
// the SIP entry with a known static interface pointer, so that the
// dispatch folds to the per-SIP thunk: B::f's postcondition is checked
// with no comparison left.
// { dg-do compile { target { c++26 && lp64 } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

int g (int);
struct B { virtual int f (int x) pre (x > 0) post (r: r > 0); };
struct D : B { int f (int x) override; };
int D::f (int x) { return g (x); }
int known (int x) { D d; B *b = &d; return b->f (x); }

// { dg-final { scan-assembler {\n_Z5knowni:\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t_Z1gi\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation_post_enforce} } }
// { dg-final { scan-assembler-not {\n_Z5knowni:\n(?:(?!\t\.size)[^\n]*\n)*?_ZTV1B} } }
