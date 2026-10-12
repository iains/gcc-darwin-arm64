/* { dg-do compile } */
/* { dg-options "-O2 --save-temps -fno-schedule-insns2" } */
/* { dg-final { check-function-bodies {"**" "*E"} "" "" { target { ! *-*-darwin* } } } } */
/* { dg-final { check-function-bodies {"**" "*M"} "" "" { target *-*-darwin* } } } */


/*
** uadd:
*E	lsl	w([0-9]+), w0, 24
*E	adds	w([0-9]+), w\1, w1, lsl 24
*E	csinv	w([0-9]+), w\2, wzr, cc
*E	lsr	w0, w\3, 24
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqadd	b\1, b\1, b\2
*M	umov	w0, v\1\.b\[0\]
**	ret
*/

/*
** uadd2:
*E	lsl	w([0-9]+), w0, 24
*E	adds	w([0-9]+), w\1, w1, lsl 24
*E	csinv	w([0-9]+), w\2, wzr, cc
*E	lsr	w0, w\3, 24
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqadd	b\1, b\1, b\2
*M	umov	w0, v\1\.b\[0\]
**	ret
*/

/*
** usub:
*E	lsl	w([0-9]+), w0, 24
*E	subs	w([0-9]+), w\1, w1, lsl 24
*E	csel	w([0-9]+), w\2, wzr, cs
*E	lsr	w0, w\3, 24
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqsub	b\1, b\1, b\2
*M	umov	w0, v\1\.b\[0\]
**	ret
*/

#include <limits.h>

#define UT unsigned char
#define UMAX UCHAR_MAX
#define UMIN 0

#include "saturating_arithmetic.inc"
