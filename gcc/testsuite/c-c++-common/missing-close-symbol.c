/* { dg-options "-fdiagnostics-show-caret" } */

/* Darwin enables -fallow-extra-keywords by default (a clang extension needed
   to handle the SDK headers), which makes _Static_assert a keyword in C++ as
   well as C.  The malformed _Static_assert below is then recovered through the
   C++ static_assert path, which reports the unterminated message operand as a
   C++26 user-generated message and emits two cascaded errors and a warning on
   top of the diagnostic under test.  Switch the extension off here so that
   the test exercises the path it was written for.  */
/* { dg-additional-options "-fno-allow-extra-keywords" { target *-*-darwin* } } */

/* Verify that the C/C++ frontends show the pertinent opening symbol when
   a closing symbol is missing.  */

/* Verify that, when they are on the same line, that the opening symbol is
   shown as a secondary range within the main diagnostic.  */

void test_static_assert_same_line (void)
{
  _Static_assert(sizeof(int) >= sizeof(char), "msg"; /* { dg-error "expected '\\)' before ';' token" } */
  /* { dg-begin-multiline-output "" }
   _Static_assert(sizeof(int) >= sizeof(char), "msg";
                 ~                                  ^
                                                    )
     { dg-end-multiline-output "" } */
}

/* Verify that, when they are on different lines, that the opening symbol is
   shown via a secondary diagnostic.  */

void test_static_assert_different_line (void)
{
  _Static_assert(sizeof(int) >= sizeof(char), /* { dg-message "to match this '\\('" } */
		 "msg"; /* { dg-error "expected '\\)' before ';' token" } */
  /* { dg-begin-multiline-output "" }
                  "msg";
                       ^
                       )
     { dg-end-multiline-output "" } */
  /* { dg-begin-multiline-output "" }
   _Static_assert(sizeof(int) >= sizeof(char),
                 ^
     { dg-end-multiline-output "" } */
}
