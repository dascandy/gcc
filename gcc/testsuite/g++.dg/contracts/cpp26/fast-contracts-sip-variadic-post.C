// -ffast-contracts with P3097: a call of a C-variadic virtual function
// passes its static interface pointer, and assumes its postcondition, which
// the per-SIP thunk of the function that overrides it checks: the SIP entry
// starts a va_list of the variadic arguments, and passes it to the thunk,
// which passes it to the overrider's va_list clone.
// { dg-do compile { target { c++26 && { x86_64-*-linux* && lp64 } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

#include <cstdarg>

struct B { virtual int f (int x, ...) pre (x > 0) post (r: r > 0); };
struct D : B { int f (int x, ...) override; };
int D::f (int x, ...)
{
  va_list ap;
  va_start (ap, x);
  int r = va_arg (ap, int);
  va_end (ap);
  return r;
}

int use (B *p, int x) { return p->f (x, 1); }

// { dg-final { scan-assembler {\n_Z3useP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\tmovl\t\$_ZTV1B\+16, %r10d\n} } }
// { dg-final { scan-assembler-not {\n_Z3useP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation_post} } }
// The per-SIP thunk is inlined into the entry.
// { dg-final { scan-assembler {\n_ZN1D1fEiz\.sip:\n(?:(?!\t\.size)[^\n]*\n)*?\tcmpq\t\$_ZTV1B\+16, %r10\n} } }
// { dg-final { scan-assembler {\n_ZN1D1fEiz\.sip:\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t_ZN1D1fEiz\.va\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t__cxa_contract_violation_post_enforce} } }
// { dg-final { scan-assembler {\n_ZN1D1fEiz\.va:\n} } }
