// The tls wrapper must reach across translation units at every optimisation
// level.

// { dg-do run { target c++11 } }
// { dg-require-effective-target tls_runtime }
// { dg-additional-sources "pr106435-aux.cc" }

extern thread_local int constant_init;
extern thread_local int dynamic_init;

int
main ()
{
  if ((constant_init != 42) || (dynamic_init != 30))
    __builtin_abort ();
  return 0;
}
