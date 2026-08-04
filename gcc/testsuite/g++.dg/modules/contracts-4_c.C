// Contracts on a function declared by two different modules: the importer.
// { dg-additional-options "-fmodules -fcontracts" }

import contracts_mod_a;
import contracts_mod_b;

// case 1 -- 'one_sided' has contracts in contracts_mod_a and none in
// contracts_mod_b.  Two first declarations that are not identical, so this is
// ill-formed; omitting them is not the permitted omission.
// { dg-error "first declarations .* have differing contracts" "case 1: contracts in one interface only" { target *-*-* } 0 }

// case 2 -- 'mismatched' has contracts in both, with different conditions.
// { dg-error "first declarations .* have mismatched contracts" "case 2: conditions differ across modules" { target *-*-* } 0 }

// case 3 ('neither', no contracts either side) and case 4 ('matching',
// identical contracts) are well-formed and must produce no diagnostic.

int
main ()
{
  int r = 0;

  r += one_sided (1);   // case 1: ill-formed, diagnosed above
  r += mismatched (1);   // case 2: ill-formed, diagnosed above
  r += neither (1);     // case 3: no contracts, nothing to check
  r += matching (1);    // case 4: the agreed contracts apply

  return r;
}
