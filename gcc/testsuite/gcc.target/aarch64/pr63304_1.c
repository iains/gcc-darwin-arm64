/* { dg-do assemble } */
/* { dg-require-effective-target lp64 } */
/* The second function sets the large code model with a target pragma, so the
   whole test needs that model to be available: without it the compilation
   fails and there is nothing left to scan, the count below already being
   conditional on the same property.  */
/* { dg-require-effective-target aarch64_mcmodel_large } */
/* { dg-options "-O1 --save-temps" } */

#pragma GCC push_options
#pragma GCC target ("+nothing+simd,cmodel=small")

int
cal (double a)
{
  double b = 3.2;
  double c = 2.2;
  if ((a + b) != c)
    return 0;
  else
    return 1;
}

#pragma GCC push_options

#pragma GCC target ("cmodel=large")

int
cal2 (double a)
{

  double b = 3.2;
  double c = 2.2;
  if ((a + b) != c)
    return 0;
  else
    return 1;
}

#pragma GCC pop_options

int
cal3 (double a)
{

  double b = 3.2;
  double c = 2.2;
  if ((a + b) != c)
    return 0;
  else
    return 1;
}

/* The middle function needs the large code model, so the count is only
   correct when that model is supported.  */
/* { dg-final { scan-assembler-times "adrp" 3 { target aarch64_mcmodel_large } } } */
