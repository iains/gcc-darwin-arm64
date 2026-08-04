// { dg-additional-options {-fmodules-ts -fcontracts -fcontract-evaluation-semantic=observe} }
import foo;

int main(int, char**)
{
  int x = -1;

  fn_iso(x--);
  fn1(x--);
  fn2(x--);
  fn3(x--);
  fn_in1(x--);
  fn_in2(x--);
//  __builtin_printf ("violation count : %d violation line sum: %d\n",
//		     violation_count, violation_line_sum);
  if (violation_count != 6)
    __builtin_abort ();
  if (violation_line_sum != 723)
    __builtin_abort ();
  return 0;
}

// { dg-output "pre_print.-1.(\n|\r\n|\r)*" }
// { dg-output "violation: 1 12(\n|\r\n|\r)*" }
// { dg-output "fn_iso.-1.(\n|\r\n|\r)*" }

