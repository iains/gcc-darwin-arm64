// Basic check for contracts streaming in and out, no merging.

// { dg-module-do run { target c++26 } }
// { dg-additional-options {-fmodules-ts -fcontracts} }

export module contracts_0;
// { dg-module-cmi contracts_0 }

export int basic (int i)
  pre (i >= 0)
  post (r: r >= 0)
{
  return i + i;
}
