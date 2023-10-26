/* { dg-do compile } */
/* { dg-options "-O2" } */

#ifdef __APPLE__
# define TYPE _Float128
#else
# define TYPE long double
#endif

void bar (TYPE);
void
foo (void)
{
  bar (0.0);
}

/* { dg-final { scan-assembler "movi\\tv0\.2d, #0" } } */
