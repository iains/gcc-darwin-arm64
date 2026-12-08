/* PR c/60915 */
/* { dg-do compile } */
/* Darwin defaults -fallow-extended-attribute-placement on for clang
   compatibility, which accepts the attribute here and re-treats it as a
   prefix attribute, so there is nothing left to diagnose.  Turn the
   extension off so the test exercises the diagnostic it was written for.  */
/* { dg-additional-options "-fno-allow-extended-attribute-placement" } */

void /* { dg-error "attributes should be specified before the declarator in a function definition" } */
foo (void) __attribute__((__visibility__("default")))
{
}
