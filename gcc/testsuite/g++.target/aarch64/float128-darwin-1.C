/* { dg-do run { target { aarch64*-*-darwin* } } } */
/* { dg-options "-Wno-pedantic -std=gnu++11" } */
#include <limits>
#include <string>
#include <typeinfo>
#include <type_traits>

#if __SIZEOF_FLOAT128__ != 16
#error "__SIZEOF_FLOAT128__ should be 16"
#endif

// With __SIZEOF_FLOAT128__ defined, libstdc++ treats __float128 as a
// floating-point type.
static_assert (std::numeric_limits<__float128>::is_specialized, "");
static_assert (std::is_floating_point<__float128>::value, "");

void foo ()
{
  float x1 = 1.0q;
  double x2 = 1.0q;
  long double x3 = 1.0q;
  
  _Float128 w1 = 0;
  __float128 w2 = 0;

  float y1 = w1; // { dg-warning "with greater conversion rank" }
  double y2 = w1; // { dg-warning "with greater conversion rank" }
  long double y3 = w1; // { dg-warning "with greater conversion rank" }

  float z1 = w2;
  double z2 = w2;
  long double z3 = w2;
}

int main ()
{
  // Check the correct mangling of floating-point types
  if (typeid(float).name() != std::string("f"))
    __builtin_abort();
  if (typeid(double).name() != std::string("d"))
    __builtin_abort();
  if (typeid(long double).name() != std::string("e"))
    __builtin_abort();
  if (typeid(__float128).name() != std::string("g"))
    __builtin_abort();
  if (typeid(_Float128).name() != std::string("DF128_"))
    __builtin_abort();
  if (typeid(1.0q).name() != std::string("g"))
    __builtin_abort();
}
