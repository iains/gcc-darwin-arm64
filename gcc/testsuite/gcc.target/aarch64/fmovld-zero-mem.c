/* { dg-do compile } */
/* { dg-options "-O2" } */

#ifdef __APPLE__
# define TYPE _Float128
#else
# define TYPE long double
#endif

void
foo (TYPE *output)
{
  *output = 0.0;
}

/* { dg-final { scan-assembler "stp\\txzr, xzr, \\\[x0\\\]" } } */
