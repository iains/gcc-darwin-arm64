// If we can see the definition at the use site, we don't need to bother
// with a wrapper.
//
// That holds only where the init function can be published as the cross-TU
// interface, which requires an alias.  Where aliases are unavailable the
// wrapper is the interface instead the  defining translation unit must emit
// it even for a constant-initialized variable.

// { dg-do compile { target c++11 } }
// { dg-require-effective-target tls }
// { dg-final { scan-assembler-not "_ZTW1i" { target alias } } }
// { dg-final { scan-assembler "_ZTW1i" { target { ! alias } } } }

thread_local int i = 42;

int main()
{
  return i - 42;
}
