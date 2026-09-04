// PR c++/106435

struct Q { Q (); int y; };
inline thread_local Q iq;

int q_ctors = 0;
Q::Q () : y (7) { ++q_ctors; }

extern int from_first_tu ();

int
main ()
{
  if (from_first_tu () != 7)
    __builtin_abort ();
  if (iq.y != 7)
    __builtin_abort ();
  /* One variable, so one construction -- not one per translation unit.  */
  if (q_ctors != 1)
    __builtin_abort ();
}
