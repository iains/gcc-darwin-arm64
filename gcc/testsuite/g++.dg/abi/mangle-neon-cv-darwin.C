// Test that cv-qualified AdvSIMD (NEON) vector types keep their Darwin names
// when mangled, and are not mangled as the GNU vector type of the same layout
// (darwinpcs D.18a).  The expected names are those of the platform compiler.

// { dg-do assemble { target aarch64*-*-darwin* } }
// { dg-additional-options "-save-temps" }

#include <arm_neon.h>

typedef int gv __attribute__ ((vector_size (16)));

/* Two distinct functions: before the fix both were __Z1fRKDv4_i.  */
void f (const int32x4_t &) {}
void f (const gv &) {}

void r1 (const int32x4_t &, int32x4_t) {}
void r2 (int32x4_t, const int32x4_t &) {}
void r3 (const int32x4_t &, const int32x4_t &) {}
void r4 (const int32x4_t *, int32x4_t *, int32x4_t) {}
void r5 (const int32x4_t &, gv) {}
void r6 (const int32x4_t &, const gv &) {}
void c1 (const float32x2_t *) {}
void c2 (volatile int8x16_t *) {}
void c3 (const volatile poly16x8_t &) {}
template <typename T> void tm (T *) {}
template void tm<const int32x4_t> (const int32x4_t *);

// { dg-final { scan-assembler "__Z1fRK17__simd128_int32_t:" } }
// { dg-final { scan-assembler "__Z1fRKDv4_i:" } }
// { dg-final { scan-assembler "__Z2r1RK17__simd128_int32_tS_:" } }
// { dg-final { scan-assembler "__Z2r217__simd128_int32_tRKS_:" } }
// { dg-final { scan-assembler "__Z2r3RK17__simd128_int32_tS1_:" } }
// { dg-final { scan-assembler "__Z2r4PK17__simd128_int32_tPS_S_:" } }
// { dg-final { scan-assembler "__Z2r5RK17__simd128_int32_tDv4_i:" } }
// { dg-final { scan-assembler "__Z2r6RK17__simd128_int32_tRKDv4_i:" } }
// { dg-final { scan-assembler "__Z2c1PK18__simd64_float32_t:" } }
// { dg-final { scan-assembler "__Z2c2PV16__simd128_int8_t:" } }
// { dg-final { scan-assembler "__Z2c3RVK18__simd128_poly16_t:" } }
// { dg-final { scan-assembler "__Z2tmIK17__simd128_int32_tEvPT_:" } }
