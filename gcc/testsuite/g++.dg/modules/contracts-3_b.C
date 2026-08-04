// { dg-module-do run }
// { dg-require-effective-target c++26 }
// { dg-additional-options {-fmodules-ts -fcontracts -fcontract-evaluation-semantic=observe} }
// { dg-skip-if "requires hosted libstdc++ for cstdio" { ! hostedlib } }

#include <cstdio>
import foo;

template<typename T>
bool bar_fn_pre(T n) { printf("bar fn pre(%d)\n", n); return true; }

template<typename T>
T bar_fn(T n)
  pre ( bar_fn_pre(n) && n > 0 )
{
  printf("%s(%d)\n", __FUNCTION__, n);
  return n;
}

int main(int, char**)
{
  nontemplate(5); // violation
  nontemplate(-5); // violation
  fn(5); // violation
  fn(-5); // violation
  fn(5.3); // violation
  fn(-5.3); // violation
  void_fn(5); // violation
  void_fn(-5); // OK
  bar_fn(5); // OK
  bar_fn(-5); // violation
  __builtin_printf ("Violation count : %d\n", violation_count);
  if (violation_count != 8)
    __builtin_abort ();
  return 0;
}
