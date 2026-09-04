// Additional source for thread_local-abi-crosstu.C.  (Internally, PR c++/106435.)
//  It sees no definition of
// q, so it must reach it through the wrapper.

struct Q { Q (); int y; };

extern thread_local Q q;

int
from_other_tu ()
{
  return q.y;
}
