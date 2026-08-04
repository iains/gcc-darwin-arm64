// { dg-additional-options {-fmodules-ts -fcontracts} }
// { dg-skip-if "requires hosted libstdc++ for <contracts>" { ! hostedlib } }
#include <contracts>
#include <cstdlib>

import contracts_0;

// The call below satisfies both contracts, so this should not be reached.
void
handle_contract_violation (const std::contracts::contract_violation &)
{
  std::abort ();
}

int main ()
{
  return basic (3) == 6 ? 0 : 1;
}
