// -ffast-contracts with P3097: a call through a vtable passes, in the
// static chain (%r10 on x86-64), the static interface pointer of the
// function the call names -- the address of that function's slot in the
// primary vtable of its class -- if the function has contracts, and zero
// otherwise, also for a destructor, and also for a C-variadic function.
// A call that does not dispatch passes nothing.
// { dg-do compile { target { c++26 && { x86_64-*-linux* && lp64 } } } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B
{
  virtual int f (int x) pre (x > 0);
  virtual int g (int x) post (r: r > 0);
  virtual int h (int x);
  virtual int v (int x, ...) pre (x > 0);
  virtual ~B () pre (true);
};
struct D : B { int g (int x) override; };

// D does not redeclare f: the call names B::f, slot 0 of B's vtable.
int call_f (D *d, int x) { return d->f (x); }
// B::g, slot 1.
int call_g (B *b, int x) { return b->g (x); }
// D::g has no contracts of its own.
int call_dg (D *d, int x) { return d->g (x); }
int call_h (B *b, int x) { return b->h (x); }
int call_v (B *b) { return b->v (1, 2); }
void destroy (B *b) { delete b; }
// A qualified call does not dispatch.
int call_qualified (D *d, int x) { return d->B::f (x); }

// { dg-final { scan-assembler {\n_Z6call_fP1Di:\n(?:(?!\t\.size)[^\n]*\n)*?\tmovl\t\$_ZTV1B\+16, %r10d\n} } }
// { dg-final { scan-assembler {\n_Z6call_gP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\tmovl\t\$_ZTV1B\+24, %r10d\n} } }
// { dg-final { scan-assembler {\n_Z7call_dgP1Di:\n(?:(?!\t\.size)[^\n]*\n)*?\txorl\t%r10d, %r10d\n} } }
// { dg-final { scan-assembler {\n_Z6call_hP1Bi:\n(?:(?!\t\.size)[^\n]*\n)*?\txorl\t%r10d, %r10d\n} } }
// { dg-final { scan-assembler {\n_Z6call_vP1B:\n(?:(?!\t\.size)[^\n]*\n)*?\tmovl\t\$_ZTV1B\+40, %r10d\n} } }
// { dg-final { scan-assembler {\n_Z7destroyP1B:\n(?:(?!\t\.size)[^\n]*\n)*?\txorl\t%r10d, %r10d\n} } }
// { dg-final { scan-assembler-not {\n_Z14call_qualifiedP1Di:\n(?:(?!\t\.size)[^\n]*\n)*?%r10} } }
