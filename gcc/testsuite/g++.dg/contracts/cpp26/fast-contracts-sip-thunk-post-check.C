// -ffast-contracts with P3097: the per-SIP thunk of a function that
// overrides B::f checks B::f's postconditions, which a virtual call through
// B::f assumes; the function itself does not.  The SIP entry dispatches to
// it on B's static interface pointer.
// { dg-do compile { target { c++26 && lp64 } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2 -fno-inline" }

int g (int);

struct B { virtual int f (int x) pre (x > 0) post (r: r > 0); };
struct D : B { int f (int x) override; };

int D::f (int x) { return g (x); }

// { dg-final { scan-assembler-not {\n_ZN1D1fEi:\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation} } }
// { dg-final { scan-assembler {\n_ZN1D1fEi\.sip\._ZN1B1fEi:\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t_ZN1D1fEi\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation_post_enforce} } }
// { dg-final { scan-assembler {\n_ZN1D1fEi\.sip:\n(?:(?!\t\.size)[^\n]*\n)*?\tcmpq\t\$_ZTV1B\+16, %r10\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t_ZN1D1fEi\.sip\._ZN1B1fEi\n} } }
