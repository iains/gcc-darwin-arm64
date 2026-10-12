/* { dg-do compile } */
/* { dg-options "-O2 --save-temps -fno-schedule-insns2" } */
/* { dg-final { check-function-bodies {"**" "*E"} "" "" { target { ! *-*-darwin* } } } } */
/* { dg-final { check-function-bodies {"**" "*M"} "" "" { target *-*-darwin* } } } */

/*
** uadd:
*E	lsl	w([0-9]+), w0, 16
*E	adds	w([0-9]+), w\1, w1, lsl 16
*E	csinv	w([0-9]+), w\2, wzr, cc
*E	lsr	w0, w\3, 16
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqadd	h\1, h\1, h\2
*M	umov	w0, v\1\.h\[0\]
**	ret
*/

/*
** uadd2:
*E	lsl	w([0-9]+), w0, 16
*E	adds	w([0-9]+), w\1, w1, lsl 16
*E	csinv	w([0-9]+), w\2, wzr, cc
*E	lsr	w0, w\3, 16
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqadd	h\1, h\1, h\2
*M	umov	w0, v\1\.h\[0\]
**	ret
*/

/*
** usub:
*E	lsl	w([0-9]+), w0, 16
*E	subs	w([0-9]+), w\1, w1, lsl 16
*E	csel	w([0-9]+), w\2, wzr, cs
*E	lsr	w0, w\3, 16
*M	fmov	s([0-9]+), w0
*M	fmov	s([0-9]+), w1
*M	uqsub	h\1, h\1, h\2
*M	umov	w0, v\1\.h\[0\]
**	ret
*/

#include <limits.h>

#define UT unsigned short
#define UMAX USHRT_MAX
#define UMIN 0

#include "saturating_arithmetic.inc"
