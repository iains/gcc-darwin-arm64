/* { dg-do compile } */
/* { dg-options "-O2" } */

void
label (void)
{
  __asm__ volatile ("// %[c:0] %c0" : : "i" (&&L));
L:
  return;
}

void
nzcv (void)
{
  __asm__ volatile ("// %[k:0] %k0 %[k:1] %k1" : : "i" (0), "i" (15));
}

/* Mach-O has an empty LOCAL_LABEL_PREFIX, so the local label carries no dot.  */
/* { dg-final { scan-assembler {// \.L[0-9]+ \.L[0-9]+} { target { ! *-*-darwin* } } } } */
/* { dg-final { scan-assembler {// L[0-9]+ L[0-9]+} { target *-*-darwin* } } } */
/* { dg-final { scan-assembler {// [0-9]+ [0-9]+ [0-9]+ [0-9]+} } } */
