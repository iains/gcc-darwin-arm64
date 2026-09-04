// PR c++/106435
// { dg-additional-options "-fmodules" }
// { dg-module-cmi TLS5 }

export module TLS5;

int make (int v) { return v; }

// Module linkage: attached to TLS5, but NOT exported.  A TU that imports
// TLS5 cannot name it; the implementation unit below can.
thread_local int tls_m = make (5);

export int read_tls ();
export void write_tls (int v);
