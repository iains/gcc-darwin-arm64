// The tls wrapper must survive across translation units under LTO.
//
// Where the target has no aliases the init function cannot be published, so the
// WRAPPER is the cross-TU interface and the DEFINING translation unit has to
// emit it -- even though, as here, that unit never calls it itself.  Nothing
// else in the testsuite covers this: the torture suites vary the optimisation
// level but compile one file at a time, and this property is only visible with
// two.  A regression would take the form of an undefined _ZTW* at link time,
// and only on alias-less targets.
//
// Both an unconditionally-constant initializer and a dynamic one are covered:
// for the constant case a unit that merely declares the variable still calls
// the wrapper, because it cannot see that no initialization is required.

// { dg-lto-do run }
// { dg-require-effective-target tls_runtime }
// { dg-require-effective-target c++11 }
// { dg-lto-options {{-flto} {-flto -flto-partition=none} {-flto -ffat-lto-objects}} }

int make_it () { return 30; }

thread_local int constant_init = 42;
thread_local int dynamic_init = make_it ();
