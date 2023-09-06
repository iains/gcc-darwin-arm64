/* { dg-do run { target aarch64_sme_hw } } */
/* { dg-do compile { target { ! { aarch64_sme_hw } } } } */
/* { dg-options "-O2" } */

/* A function with ZA state calls a private-ZA function, which calls a
   function that creates new ZA state.  The callee must commit the
   caller's lazy save (__arm_za_disable / __arm_tpidr2_save) before it
   uses ZA, so that the caller's ZA contents survive the call.  */

#include <arm_sme.h>

volatile int sink;

/* Uses ZA for itself, overwriting row 0.  */
__arm_new ("za") __attribute__((noipa)) void
fresh (void) __arm_streaming
{
  svbool_t p = svptrue_b8 ();
  svwrite_hor_za8_s8_m (0, 0, p, svdup_s8 (7));
  sink = svlastb_s8 (p, svread_hor_za8_s8_m (svdup_s8 (0), p, 0, 0));
}

__attribute__((noipa)) void
plain (void)
{
  fresh ();
}

__attribute__((noipa)) int
run (void) __arm_inout ("za") __arm_streaming
{
  svbool_t p = svptrue_b8 ();
  svwrite_hor_za8_s8_m (0, 0, p, svdup_s8 (42));
  plain ();
  svint8_t r = svread_hor_za8_s8_m (svdup_s8 (0), p, 0, 0);
  return svlastb_s8 (p, r);
}

__arm_new ("za") __attribute__((noipa)) int
top (void)
{
  return run ();
}

int
main (void)
{
  if (top () != 42)
    __builtin_abort ();
  return 0;
}
