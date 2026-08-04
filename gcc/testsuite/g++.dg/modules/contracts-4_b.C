// Contracts on a function declared by two different modules: interface B.
// { dg-additional-options "-fmodules -fcontracts" }
// { dg-module-cmi contracts_mod_b }

module;

#include "contracts-4_b.h"

export module contracts_mod_b;

export using ::one_sided;
export using ::mismatched;
export using ::neither;
export using ::matching;
