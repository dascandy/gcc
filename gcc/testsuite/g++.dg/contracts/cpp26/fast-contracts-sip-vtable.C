// -ffast-contracts with P3097: a vtable slot of a function that overrides a
// function with contracts holds the function's SIP entry, which takes the
// static interface pointer in the static chain.  The entry is hidden, has
// vague linkage, and its thunks, which pass the static chain on, are
// emitted with it, under the names of the function's with ".sip" appended.
// Any other slot holds the function itself.
// { dg-do compile { target { c++26 && { x86_64-*-linux* && lp64 } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B { virtual int f (int x) pre (x > 0); virtual int h (int x); virtual ~B (); };
struct C { virtual int g (int x) post (r: r > 0); virtual int k (int x); };
struct D : B, C
{
  int f (int x) override;
  int h (int x) override;
  int g (int x) override;
  int k (int x) override;
};
[[gnu::noipa]] int D::f (int x) { return x; }
int D::h (int x) { return x; }
[[gnu::noipa]] int D::g (int x) { return x; }
int D::k (int x) { return x; }

D *make () { return new D; }

// { dg-final { scan-assembler {\n_ZTV1D:\n\t\.quad\t0\n\t\.quad\t_ZTI1D\n\t\.quad\t_ZN1D1fEi\.sip\n\t\.quad\t_ZN1D1hEi\n\t\.quad\t_ZN1DD1Ev\n\t\.quad\t_ZN1DD0Ev\n\t\.quad\t_ZN1D1gEi\.sip\n\t\.quad\t_ZN1D1kEi\n\t\.quad\t-8\n\t\.quad\t_ZTI1D\n\t\.quad\t_ZThn8_N1D1gEi\.sip\n\t\.quad\t_ZThn8_N1D1kEi\n} } }
// { dg-final { scan-assembler {\t\.hidden\t_ZN1D1fEi\.sip\n} } }
// { dg-final { scan-assembler {\t\.hidden\t_ZThn8_N1D1gEi\.sip\n} } }
// { dg-final { scan-assembler {\t\.section\t\.text\._ZN1D1gEi\.sip,"axG",@progbits,_ZN1D1gEi\.sip,comdat\n} } }
// The entry of D::g dispatches on C::g's static interface pointer.
// { dg-final { scan-assembler {\n_ZN1D1gEi\.sip:\n(?:(?!\t\.size)[^\n]*\n)*?\tcmpq\t\$_ZTV1C\+16, %r10\n} } }
