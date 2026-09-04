// PR c++/106435

struct Q { Q (); int y; };
template <class T> struct W { static thread_local Q q; };
template <class T> thread_local Q W<T>::q;

int q_ctors = 0;
Q::Q () : y (5) { ++q_ctors; }

extern int from_first_tu ();

int
main ()
{
  if (from_first_tu () != 5)
    __builtin_abort ();
  if (W<int>::q.y != 5)
    __builtin_abort ();
  /* One variable, so one construction -- not one per translation unit.  */
  if (q_ctors != 1)
    __builtin_abort ();
}
