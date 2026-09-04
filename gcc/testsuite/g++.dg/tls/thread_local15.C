// PR c++/106435

// Cross-TU dynamic initialisation of a VAGUE-LINKAGE thread_local -- here a
// template static data member, so it is defined in every translation unit that
// uses it.  Its initialiser must still run exactly once for the variable, not
// once per translation unit.  Complements thread_local13/14, which cover a
// variable with a single definition.

// { dg-do run { target c++11 } }
// { dg-options "-O2" }
// { dg-add-options tls }
// { dg-require-effective-target tls_runtime }
// { dg-additional-sources "thread_local15-aux.cc" }

struct Q { Q (); int y; };
template <class T> struct W { static thread_local Q q; };
template <class T> thread_local Q W<T>::q;

/* Called from the other TU, and it is the FIRST access to the variable in
   the program, so the initialiser must have run by the time we read it --
   whichever TU performs it.  Report the value, so that main () sees the
   same object this TU does.  */

int
from_first_tu ()
{
  if (!W<int>::q.y)
    __builtin_abort ();
  return W<int>::q.y;
}
