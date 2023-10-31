/* { dg-do compile } */
/* An operand that is not a symbol reference must give an error for '%A',
   not an ICE.  */

void
f (void)
{
  __asm__ __volatile__ ("adrp x0, %A0" :: "i" (42)); /* { dg-error "invalid operand for '%A'" } */
}
