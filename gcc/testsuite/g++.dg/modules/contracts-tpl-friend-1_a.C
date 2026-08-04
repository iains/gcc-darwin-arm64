// { dg-require-effective-target c++26 }
// { dg-additional-options {-fmodules-ts -fcontracts -fcontract-evaluation-semantic=observe} }

export module foo;
// { dg-module-cmi foo }

void foo (int x, void *) pre ( x > 0 );
void foo (float x, void *) pre ( x > 0 );

template <typename T> class TPL
{
  friend void foo (T, void *); // { dg-warning "non-template function" }

  T member;
};

template class TPL<float>;  // instantiate

