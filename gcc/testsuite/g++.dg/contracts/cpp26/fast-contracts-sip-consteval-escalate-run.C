// -ffast-contracts with P3097: the vtable slots of an overrider that is
// promoted to an immediate function after its vtable referred to its
// static interface pointer entry, in the primary vtable and in that of a
// base other than the first, are cleared, as an immediate function's are:
// the entry and its this-adjusting thunk are never emitted.  The other
// entries of the same vtables are, and dispatch as usual.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-p3097 -ffast-contracts -O0" }
// { dg-skip-if "requires hosted libstdc++ for stdc++exp" { ! hostedlib } }

consteval int ce (int x) { return x; }

struct B
{
  virtual int f (int x) const pre (x > 0) post (r: r > 0);
  virtual int g (int x) const pre (x > 0) { return x; }
};
int B::f (int x) const { return x; }

struct A { int a = 1; virtual int h () const { return 0; } };

template <class T>
struct D : A, B
{
  constexpr int f (int x) const override { return ce (x) + 1; }
  int g (int x) const override { return x + 2; }
};

template <class T>
struct E : B { constexpr int f (int x) const override { return x + 3; } };

__attribute__ ((noipa)) int use_g (B &b) { return b.g (1); }
__attribute__ ((noipa)) int use_f (B &b) { return b.f (1); }

int
main ()
{
  D<int> d;
  E<int> e;
  if (use_g (d) != 3 || use_f (e) != 4)
    __builtin_abort ();
}

