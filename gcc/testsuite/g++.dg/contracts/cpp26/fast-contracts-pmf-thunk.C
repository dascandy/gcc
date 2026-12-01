// -ffast-contracts with P3097: a pointer to member function made from a
// virtual function points to a thunk that checks its preconditions and
// dispatches, passing the static interface pointer of the function, or
// zero, as a virtual call does, with the layout of a pointer to a
// non-virtual function, whether or not the function has a precondition.
// The thunk has vague linkage, so that such pointers compare equal across
// translation units.  The thunk of a C-variadic virtual function passes
// its variadic arguments in a va_list, with the SIP, in a context it points
// to in the static chain, with the lowest bit set.
// { dg-do compile { target { c++26 && { i?86-*-linux* x86_64-*-linux* } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B
{
  virtual int f (int x) pre (x > 0);
  virtual int g (int x);
  virtual int v (int x, ...) pre (x > 0);
};

int (B::*make_f ()) (int) { return &B::f; }
int (B::*make_g ()) (int) { return &B::g; }
int (B::*make_v ()) (int, ...) { return &B::v; }

// A call through a constant pointer checks the precondition.
int via_const (B *b, int x) { int (B::*p) (int) = &B::f; return (b->*p) (x); }

// { dg-final { scan-assembler {\n_Z6make_fv:\n(?:(?!\t\.size)[^\n]*\n)*?\tmov[lq]\t\$_ZN1B1fEi\.contract_virtual, } } }
// { dg-final { scan-assembler {\n_Z6make_gv:\n(?:(?!\t\.size)[^\n]*\n)*?\tmov[lq]\t\$_ZN1B1gEi\.contract_virtual, } } }
// { dg-final { scan-assembler {\n_ZN1B1fEi\.contract_virtual:\n(?:(?!\t\.size)[^\n]*\n)*?\tmovl\t\$_ZTV1B\+16, %r10d\n} { target { x86_64-*-linux* && lp64 } } } }
// { dg-final { scan-assembler {\n_ZN1B1gEi\.contract_virtual:\n(?:(?!\t\.size)[^\n]*\n)*?\txorl\t%r10d, %r10d\n} { target { x86_64-*-linux* && lp64 } } } }
// { dg-final { scan-assembler {\n_Z6make_vv:\n(?:(?!\t\.size)[^\n]*\n)*?\tmov[lq]\t\$_ZN1B1vEiz\.contract_virtual, } } }
// { dg-final { scan-assembler {\n_ZN1B1vEiz\.contract_virtual:\n(?:(?!\t\.size)[^\n]*\n)*?\tleaq\t[0-9]*[13579]\(%rsp\), %r10\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t\*} { target { x86_64-*-linux* && lp64 } } } }
// { dg-final { scan-assembler {\n_ZN1B1vEiz\.contract_virtual:\n(?:(?!\t\.size)[^\n]*\n)*?\tcall\t__cxa_contract_violation_pre_enforce} } }
// { dg-final { scan-assembler {\t\.weak\t_ZN1B1fEi\.contract_virtual\n} } }
// { dg-final { scan-assembler {\t\.section\t\.text\._ZN1B1fEi\.contract_virtual,"axG",@progbits,_ZN1B1fEi\.contract_virtual,comdat\n} } }
// { dg-final { scan-assembler {\n_Z9via_constP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\t(?:call|jmp)\t__cxa_contract_violation_pre_enforce} } }
