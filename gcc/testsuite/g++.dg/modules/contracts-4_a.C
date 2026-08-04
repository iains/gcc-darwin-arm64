// Contracts on a function declared by two different modules: interface A.
// { dg-do compile { target c++23 } }
// { dg-additional-options "-fmodules -fcontracts" }
// { dg-module-cmi contracts_mod_a }

module;

#include "contracts-4_a.h"

export module contracts_mod_a;

// A global-module entity is not exported by being declared in the GMF; the
// using-declaration is what makes it visible to an importer.
export using ::one_sided;
export using ::mismatched;
export using ::neither;
export using ::matching;
