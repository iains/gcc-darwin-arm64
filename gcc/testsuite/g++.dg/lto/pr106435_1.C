extern thread_local int constant_init;
extern thread_local int dynamic_init;

int
main ()
{
  if ((constant_init != 42) || (dynamic_init != 30))
    __builtin_abort ();
  return 0;
}
