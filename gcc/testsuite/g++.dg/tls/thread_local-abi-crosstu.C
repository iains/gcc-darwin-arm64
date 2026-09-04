// Conformance with the thread_local ABI: THE GUARANTEE THE PUBLISHED SYMBOLS
// EXIST TO PROVIDE -- a variable with dynamic initialisation is initialised
// before first use in a translation unit that cannot see its definition, and
// once per thread.  (Internally, PR c++/106435.)
//
// Read from a SECOND THREAD, which is what the rest of the directory does not
// do across translation units.  Where the
// assembler provides no symbol alias the wrapper is the cross-TU interface,
// so a translation unit that cannot see the definition reaches the variable
// through it -- and must do so correctly in a thread that did not define it.
//
// thread_local13/14 cover cross-TU initialisation of a variable with a single
// definition and thread_local15/16 the vague-linkage case, but every test in
// this directory that creates a thread is single-TU.  The initialiser must run
// once per THREAD, not once per translation unit.

// { dg-do run { target c++11 } }
// { dg-options "-O2 -pthread" }
// { dg-add-options tls }
// { dg-require-effective-target tls_runtime }
// { dg-require-effective-target pthread }
// { dg-require-effective-target non_bionic }
// { dg-additional-sources "thread_local-abi-crosstu-aux.cc" }

#include <pthread.h>

struct Q { Q (); int y; };

int inits;

Q::Q () : y (42) { ++inits; }

/* A single definition, in this translation unit only.  */
thread_local Q q;

/* Defined in the other translation unit, which sees only a declaration of Q
   and of q, so it has to go through the wrapper.  */
extern int from_other_tu ();

static void *
thread_main (void *)
{
  /* The first access to q in this thread, and it comes from the TU that
     cannot see the definition.  */
  if (from_other_tu () != 42)
    __builtin_abort ();
  return 0;
}

int
main ()
{
  pthread_t t;

  if (pthread_create (&t, 0, thread_main, 0) != 0)
    return 0;
  if (pthread_join (t, 0) != 0)
    return 0;

  if (from_other_tu () != 42)
    __builtin_abort ();

  /* Once per thread -- this one and the one above -- and not once per
     translation unit.  */
  if (inits != 2)
    __builtin_abort ();

  return 0;
}
