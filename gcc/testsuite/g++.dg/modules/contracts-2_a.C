// Basic test to ensure that guarded function contracts are correctly
// serialized and deserialized through the CMI.
// This also tries to ensure that entities referenced in a function's
// contracts are correctly marked as a dependency of the function itself and
// serialized in the correct order.
// { dg-module-do run { target c++26 } }
// { dg-require-effective-target c++26 }
// { dg-additional-options {-fmodules-ts -fcontracts -fcontract-evaluation-semantic=observe} }
module;
#include <contracts>
#include <cstdio>
export module foo;
// { dg-module-cmi foo }

export int violation_count{0};
export int violation_line_sum{0};
export extern "C++" void
handle_contract_violation (const std::contracts::contract_violation &violation)
{
  violation_count++;
  violation_line_sum += violation.location ().line () * violation_count;
  printf("violation: %d %d %d\n", violation_count,
	 violation.location ().line (),violation_line_sum);
}

export int pre_print(int n) { printf("pre_print(%d)\n", n); return n; }

export int fn2(int n) pre ( pre_print(n) > 0 );
export int fn_in2(int n) pre ( pre_print(n) > 0 );

export int fn_in1(int n) pre ( pre_print(n) > 0 )
{
  printf("%s blah (%d)\n", __FUNCTION__, n);
  return n;
}
export int fn_in2(int x) 
{
  printf("%s(%d)\n", __FUNCTION__, x);
  return x;
}

export int fn_iso(int n) pre ( pre_print(n) > 0 );

export int fn1(int n)
  pre ( pre_print(n) > 0 );

export int fn2(int n) ;

export int pre_print2(int n);

export int fn3(int n)
  pre ( pre_print2(n) > 0 );

// { dg-skip-if "requires hosted libstdc++ for cstdio" { ! hostedlib } }
