// A constructor with a precondition checked by the caller, called in a
// default member initializer or a default argument: the copy of the
// initializer must still construct the object in place.
// { dg-do run { target c++26 } }
// { dg-additional-options "-fcontracts -fcontracts-client-check=pre" }

// Non-trivial destructor.
struct A { int v; A (int x) noexcept pre (x > 0) : v (x) {} ~A () {} };
// Trivially copyable: the object must still be the one constructed.
struct B { int v; int w; B (int x) pre (x > 0) : v (x), w (x + 1) {} };
// Self-referential: must be constructed in place.
struct P { P *self; P (int x) pre (x > 0) : self (this) {} P (const P &) = delete; };
// Precondition naming this.
struct Q { int lim = 10; Q (int x) pre (this != nullptr) : lim (x) {} ~Q () {} };

struct NSDMI
{
  NSDMI () {}
  NSDMI (int) {}
  A a{ 1 };
  B b{ 2 };
  P p{ 3 };
  Q q{ 4 };
  A a2 = A (5);
  B b2 = B (6);
};

struct Agg { A a{ 7 }; B b{ 8 }; P p{ 9 }; };

int da (A a = A (11)) { return a.v; }
int db (B b = B (12)) { return b.v * 100 + b.w; }
bool dp (const P &p = P (13)) { return p.self == &p; }

int
main ()
{
  for (int i = 0; i < 2; i++)
    {
      NSDMI n, m (i);
      NSDMI *ns[] = { &n, &m };
      for (NSDMI *s : ns)
	if (s->a.v != 1 || s->b.v != 2 || s->b.w != 3 || s->p.self != &s->p
	    || s->q.lim != 4 || s->a2.v != 5 || s->b2.v != 6 || s->b2.w != 7)
	  __builtin_abort ();
      Agg g;
      Agg h{};
      Agg *as[] = { &g, &h };
      for (Agg *s : as)
	if (s->a.v != 7 || s->b.v != 8 || s->b.w != 9 || s->p.self != &s->p)
	  __builtin_abort ();
      if (da () != 11 || db () != 1213 || !dp ())
	__builtin_abort ();
    }
}
