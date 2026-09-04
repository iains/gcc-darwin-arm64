// Darwin's C++ TLS ABI: a dynamically-initialised thread_local DEFINED in a
// module interface unit.  Where the wrapper is the cross-TU interface symbol
// (targets without symbol aliases), the definition makes the variable itself
// non-public, so check that an importer still binds to the exported wrapper
// rather than re-deriving a translation-unit-local one.
// PR c++/106435
// { dg-require-effective-target c++20 }
// { dg-additional-options "-fmodules" }
// { dg-module-cmi TLS4 }
// { dg-add-options tls }
// { dg-require-effective-target tls_runtime }

export module TLS4;

int make (int v) { return v; }

// Defined HERE, in the CMI-writing unit -- unlike tls-1/tls-2, where the
// definition lives in an importer or an implementation unit.
export thread_local int tls_dyn = make (41);
