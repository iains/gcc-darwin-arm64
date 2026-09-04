// PR c++/106435
// { dg-additional-options "-fmodules" }

module TLS5;

// Reads the module-linkage thread_local from a DIFFERENT TU of the same
// module, so the wrapper must be reachable across the two objects.
int read_tls () { return tls_m; }
void write_tls (int v) { tls_m = v; }
