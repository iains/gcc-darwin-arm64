// Conformance with Darwin's thread_local ABI: THE BINDINGS OF THE PUBLISHED
// SYMBOLS.  (Internally, PR c++/106435.)
//
// Separate from thread_local-abi-wrapper.C, which tests which symbols exist:
// asserting a symbol's *binding* rather than its presence needs Mach-O
// directive spellings, so this file is Darwin-specific by construction.
//
// Gated on emulated TLS as well as on Mach-O: the variable is reached through
// its __emutls_v proxy here, and gating on that keeps the test from passing
// vacuously if the native-TLS implementation changes the spelling.

// { dg-do compile { target { *-*-darwin* && { c++20 && { ! tls_native } } } } }
// { dg-require-effective-target tls }
// { dg-require-weak "" }
// { dg-options "-O1" }

// The wrapper has replaced the variable as the interface symbol, so the
// wrapper is published and the variable is not.
// { dg-final { scan-assembler "\\.globl\[ \t\]+__ZTW1s" } }
// { dg-final { scan-assembler-not "\\.globl\[ \t\]+___emutls_v\\.s" } }

// A weak variable keeps its own definition public so that definitions
// coalesce, and the wrapper that fronts it is weak for the same reason.
// { dg-final { scan-assembler "\\.weak_definition\[ \t\]+__ZTW1w" } }
// { dg-final { scan-assembler "\\.globl\[ \t\]+___emutls_v\\.w" } }

// constinit carries the no-dynamic-initialization guarantee in the
// declaration, so the variable remains an interface in its own right.
// { dg-final { scan-assembler "\\.globl\[ \t\]+___emutls_v\\.c" } }

// A wrapper is never more visible than the variable it stands for, so a
// hidden variable gets a hidden wrapper.  Note that a hidden symbol carries
// .globl as well, so .private_extern is what discriminates; the check on H
// would not mean anything without the negative one on S.
// { dg-final { scan-assembler "\\.private_extern\[ \t\]+__ZTW1h" } }
// { dg-final { scan-assembler-not "\\.private_extern\[ \t\]+__ZTW1s" } }

int f ();

thread_local int s = f ();
__attribute__((weak)) thread_local int w = f ();
constinit thread_local int c = 42;
__attribute__((visibility("hidden"))) thread_local int h = f ();

int
g ()
{
  return s + w + c + h;
}
