// Conformance with the thread_local ABI under LTO: A VARIABLE THAT MAY BE
// DEFINED IN MORE THAN ONE TRANSLATION UNIT, OR IN NONE.
// (Internally, PR c++/106435.)
//
// pr106435_0.C covers a variable with a single definition.  The two remaining
// cases are the ones whose published symbols differ: a weak variable, which
// may have no definition at run time, and a vague-linkage variable, which may
// be defined in several translation units and must still name one object.
//
// Where the assembler provides no symbol alias the wrapper carries both of
// those properties, so this is the case most sensitive to how LTO places a
// symbol -- which is why all three partitioning configurations are used.

// { dg-lto-do run }
// { dg-require-effective-target tls_runtime }
// { dg-require-effective-target c++11 }
// { dg-require-weak "" }
// { dg-lto-options {{-flto} {-flto -flto-partition=none} {-flto -ffat-lto-objects}} }

int weak_inits;
int vague_inits;

/* Separate counters and separate values, so that neither assertion depends on
   the order in which the two variables are initialized.  */
int make_weak () { ++weak_inits; return 11; }
int make_vague () { ++vague_inits; return 22; }

/* May have no definition at run time.  */
__attribute__((weak)) thread_local int weak_dyn = make_weak ();

/* Vague linkage: defined in both translation units, exactly as a header would
   give it, and must resolve to one object.  */
template<class T> struct S { static thread_local int v; };
template<class T> thread_local int S<T>::v = make_vague ();

/* Reads the vague-linkage variable through this unit's own definition.  */
int
from_tu0 ()
{
  return S<int>::v;
}
