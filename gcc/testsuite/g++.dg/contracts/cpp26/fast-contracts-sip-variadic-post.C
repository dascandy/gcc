// -ffast-contracts with P3097: a C-variadic virtual function passes no
// static interface pointer, so the functions that override it have no
// per-SIP thunks, and a virtual call checks its postconditions rather than
// assume them.
// { dg-do compile { target { c++26 && { i?86-*-linux* x86_64-*-linux* } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B { virtual int f (int x, ...) pre (x > 0) post (r: r > 0); };

int use (B *p, int x) { return p->f (x, 1); }

// { dg-final { scan-assembler {\n_Z3useP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation_post_enforce} } }
