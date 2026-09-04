// PR c++/106435
// As thread_local15, but for the other kind of vague linkage: an inline
// variable, which is likewise defined in every translation unit that uses it.
// { dg-do run { target c++17 } }
// { dg-options "-O2" }
// { dg-add-options tls }
// { dg-require-effective-target tls_runtime }
// { dg-additional-sources "thread_local16-aux.cc" }

struct Q { Q (); int y; };
inline thread_local Q iq;

/* Called from the other TU, and it is the FIRST access to the variable in
   the program, so the initialiser must have run by the time we read it --
   whichever TU performs it.  Report the value, so that main () sees the
   same object this TU does.  */

int
from_first_tu ()
{
  if (!iq.y)
    __builtin_abort ();
  return iq.y;
}
