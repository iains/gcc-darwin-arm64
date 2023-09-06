/* { dg-do run { target aarch64_sme_hw } } */
/* { dg-do compile { target { ! { aarch64_sme_hw } } } } */
/* { dg-options "-O2" } */

/* The SME support routine __arm_sme_state reports that SME is available
   (bit 63) and whether the caller is in streaming mode (bit 0).  On a
   target where libgcc has to detect SME at run time, this checks that
   the detection works.  */

#include <stdint.h>

typedef struct { uint64_t x0, x1; } sme_state;
extern sme_state __arm_sme_state (void) __arm_streaming_compatible;

__attribute__((noipa)) uint64_t
state (void) __arm_streaming_compatible
{
  return __arm_sme_state ().x0;
}

__attribute__((noipa)) uint64_t
streaming_state (void) __arm_streaming
{
  return state ();
}

int
main (void)
{
  uint64_t s = state ();
  if (!(s >> 63) || (s & 1))
    __builtin_abort ();
  s = streaming_state ();
  if (!(s >> 63) || !(s & 1))
    __builtin_abort ();
  return 0;
}
