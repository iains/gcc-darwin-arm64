
// The same four global-module entities as contracts_mod_a declares.

// case 1 -- NO contracts here; contracts_mod_a's declaration has them.  Both
// are first declarations, so this is NOT the permitted omission of contracts
// on a redeclaration -- the pair is ill-formed.
int one_sided (int a);

// case 2 -- contracts here too, but the condition differs from
// contracts_mod_a's 'pre (a > 0)'.
int mismatched (int a)
  pre (a < 0);

// case 3 -- no contracts in either interface.
int neither (int a);

// case 4 -- identical to contracts_mod_a's, result name included.
int matching (int a)
  pre (a > 0)
  post (r : r >= 0);
