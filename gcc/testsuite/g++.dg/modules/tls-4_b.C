// PR c++/106435
// { dg-module-do run }
// { dg-require-effective-target c++20 }
// { dg-require-effective-target tls_runtime }
// { dg-add-options tls }
// { dg-additional-options "-fmodules" }

import TLS4;

int main ()
{
  if (tls_dyn != 41)
    __builtin_abort ();
  tls_dyn = 7;
  if (tls_dyn != 7)
    __builtin_abort ();
}
