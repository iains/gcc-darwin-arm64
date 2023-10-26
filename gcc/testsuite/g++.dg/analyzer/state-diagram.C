#include "../../gcc.dg/analyzer/analyzer-decls.h"

struct foo
{
  virtual ~foo () {}

  foo (int i) : m_i (i) {}

  int m_i;
};

void test ()
{
  foo *f = new foo (42);
} // { dg-warning "leak of 'f'" }

// On aarch64 Darwin the deleting destructor returns this (darwinpcs D.16, as
// GCC does for ARM EABI), which -Wanalyzer-use-after-free reports as a return
// of a deleted pointer (PR127569).
// { dg-excess-errors "return of deleted pointer from D0" { target aarch64*-*-darwin* } }
