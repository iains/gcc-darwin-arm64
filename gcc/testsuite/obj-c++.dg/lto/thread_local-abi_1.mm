// The other translation unit.  (Internally, PR c++/106435.)

extern thread_local int dynamic_init;
extern thread_local int constant_init;
extern int from_tu0 ();
extern int inits;

int
main ()
{
  /* Reached from a unit that cannot see either definition, so a declaring
     unit must call the wrapper even for the constant-initialized one: it
     cannot see that no initialization is required.  */
  if (dynamic_init != 42)
    __builtin_abort ();

  if (constant_init != 7)
    __builtin_abort ();

  if (from_tu0 () != 42)
    __builtin_abort ();

  if (inits != 1)
    __builtin_abort ();

  return 0;
}
