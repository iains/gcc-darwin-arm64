// The other translation unit.  (Internally, PR c++/106435.)

extern int make_vague ();

extern thread_local int weak_dyn;

/* The same vague-linkage definition as in the other unit.  */
template<class T> struct S { static thread_local int v; };
template<class T> thread_local int S<T>::v = make_vague ();

extern int from_tu0 ();
extern int weak_inits;
extern int vague_inits;

int
main ()
{
  if (weak_dyn != 11)
    __builtin_abort ();

  if (S<int>::v != 22)
    __builtin_abort ();

  /* One object, not one per translation unit.  */
  if (from_tu0 () != 22)
    __builtin_abort ();

  /* Each initializer ran exactly once in this thread.  */
  if (weak_inits != 1 || vague_inits != 1)
    __builtin_abort ();

  return 0;
}
