/* { dg-do compile } */
/* { dg-options "-O3 -march=armv8-a" } */
/* { dg-final { check-function-bodies "**" "" "" } } */

#define N 1000
short a[N] = {0};
short b[N] = {0};

/* The Darwin body does not end at the return: the narrow return is promoted in
   the callee (the D.3 rule), and the resulting and+sxth pairs are duplicated
   into tails placed after it.  With an int return the tails disappear and the
   body ends at the return.  So this is the promotion family -- the same class
   as vec-init-23.c and pr125538.c -- and not a difference the ABI requires of
   the generated code.  It is XFAILed rather than given a Mach-O body, so that
   an improvement shows as an XPASS.  */
/*
** foo: { xfail *-*-darwin* }
**	...
**	cmgt	v[0-9]+\.8h, v[0-9]+\.8h, v[0-9]+\.8h
**	addhn	v[0-9]+\.4h, v[0-9]+\.4s, v[0-9]+\.4s
**	fmov	x[0-9]+, d[0-9]+
**	cbn?z	x[0-9]+, \.L[0-9]+
**	...
**	and	x[0-9]+, x[0-9]+, 72340172838076673
**	rbit	x[0-9]+, x[0-9]+
**	clz	x[0-9]+, x[0-9]+
**	ubfx	x[0-9]+, x[0-9]+, 3, 32
**	add	w0, w0, w[0-9]+
**	...
**	ret
*/
__attribute__ ((noipa, noinline))
short foo (void)
{
  for (unsigned short i = 0; i < N; i++)
    {
      if (a[i] > b[i])
	return i;
    }
  return 0;
}
