// -ffast-contracts with P3097: the per-SIP thunks of functions that
// override others check the postconditions of the function a call named,
// with no violation where none is due: a call through B2 does not have
// B1's postconditions checked, nor the reverse, nor a call that names D::f
// either; for a covariant return; and for a base class found in two
// subobjects whose function's contract assertions name `this', only for
// the subobject whose preconditions held at entry.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O2" }

struct B1 { virtual int f (int x) pre (x > 0) post (r: r > 0); };
struct B2 { virtual int f (int x) pre (x < 0) post (r: r < 0); };
struct D : B1, B2 { int f (int x) override; };
int B1::f (int x) { return x; }
int B2::f (int x) { return x; }
int D::f (int x) { return x; }

struct A { int a = 7; };
struct C : A { int c = 1; };
struct P { virtual A *g (int x) pre (x > 0) post (r: r != nullptr && r->a == 7); };
struct Q : P { C *g (int x) override; };
C the_c;
A *P::g (int) { return &the_c; }
C *Q::g (int) { return &the_c; }

struct S
{
  int lo;
  S (int lo) : lo (lo) {}
  virtual int h (int x) pre (x > lo) post (r: r > lo + 10);
};
int S::h (int x) { return x + 11; }
struct L : S { L () : S (0) {} };
struct R : S { R () : S (100) {} };
struct LR : L, R { int h (int x) override { return x + 11; } };

__attribute__ ((noipa)) int via1 (B1 *p, int x) { return p->f (x); }
__attribute__ ((noipa)) int via2 (B2 *p, int x) { return p->f (x); }
__attribute__ ((noipa)) int viad (D *p, int x) { return p->f (x); }
__attribute__ ((noipa)) A *viap (P *p, int x) { return p->g (x); }
__attribute__ ((noipa)) int vias (S *p, int x) { return p->h (x); }

int
main ()
{
  D d;
  Q q;
  LR lr;
  if (via1 (&d, 3) != 3 || via2 (&d, -3) != -3 || viad (&d, -4) != -4)
    __builtin_abort ();
  if (viap (&q, 1) != &the_c || q.g (2) != &the_c)
    __builtin_abort ();
  /* Through L's S, whose lo is 0: R's S's precondition, x > 100, did not
     hold, so its postcondition, r > 110, is not checked.  */
  if (vias (static_cast<L *> (&lr), 5) != 16)
    __builtin_abort ();
  if (vias (static_cast<R *> (&lr), 105) != 116)
    __builtin_abort ();
}
