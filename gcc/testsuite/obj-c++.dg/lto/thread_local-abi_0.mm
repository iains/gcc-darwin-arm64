// Conformance with the thread_local ABI under LTO, for Objective-C++.
// (Internally, PR c++/106435.)
//
// Objective-C++ reaches the same front-end code as C++ through cc1objplus, so
// the published symbols are the same; what is not otherwise covered is that
// this driver exercises it under both Objective-C runtimes as well as under
// LTO, and that nothing in this directory tests thread-local storage at all.
//
// A dynamic initializer is the whole subject: it is why a thread_local
// variable needs a guard and a wrapper, and C and Objective-C have neither
// because they cannot have one.

// { dg-lto-do run }
// { dg-require-effective-target tls_runtime }

int inits;

int
make_it ()
{
  ++inits;
  return 42;
}

thread_local int dynamic_init = make_it ();
thread_local int constant_init = 7;

int
from_tu0 ()
{
  return dynamic_init;
}
