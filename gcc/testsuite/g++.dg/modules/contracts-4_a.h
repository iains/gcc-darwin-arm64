
// These four are declared in the GLOBAL MODULE FRAGMENT, so each is attached
// to the global module and is THE SAME ENTITY as the like-named declaration
// in contracts_mod_b.

// THE RULE UNDER TEST: every contracted declaration read from a module is a
// FIRST declaration.  So the two interfaces' declarations of one entity must
// carry IDENTICAL contracts, and that is the only well-formed case.  The
// latitude [dcl.contract.func] gives a redeclaration -- that it may omit the
// contracts -- is NOT available across a module boundary, because neither
// declaration is a redeclaration.

// case 1 -- contracts HERE, none on contracts_mod_b's declaration.  Two first
// declarations that are not identical => ILL-FORMED.

int one_sided (int a)
  pre (a > 0);

// case 2 -- contracts on both, but the CONDITION differs.  Same contract
// kind and same count, so the condition is the only variable under test.
int mismatched (int a)
  pre (a > 0);

// case 3 -- no contracts in either interface: the negative control.
int neither (int a);

// case 4 -- the same contracts in both interfaces.  Written textually
// identically on purpose, result name included.
int matching (int a)
  pre (a > 0)
  post (r : r >= 0);
