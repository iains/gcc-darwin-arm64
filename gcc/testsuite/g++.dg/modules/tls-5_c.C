// PR c++/106435
// { dg-module-do run }
// { dg-require-effective-target c++20 }
// { dg-require-effective-target tls_runtime }
// { dg-add-options tls }
// { dg-additional-options "-fmodules" }

import TLS5;

int main ()
{
  if (read_tls () != 5)
    __builtin_abort ();
  write_tls (9);
  if (read_tls () != 9)
    __builtin_abort ();
}
