// Definitions only -- nothing here uses either variable, so the wrapper exists
// solely because the definition point emits it.

int make_it () { return 30; }

thread_local int constant_init = 42;
thread_local int dynamic_init = make_it ();
