// Conformance with the thread_local ABI: WHICH SYMBOLS A DEFINITION PUBLISHES.
// (Internally, PR c++/106435.)
//
// The rule: publish exactly what a translation unit that cannot see the
// definition must bind to, and nothing more.  Which symbol that is depends on
// one target capability -- where the assembler provides symbol aliases it is
// the init function, and where it does not the wrapper takes that role, since
// the init function cannot then be published at all.
//
// This file states the rule for both kinds of target, so it is portable.

// Where the assembler provides no symbol alias, the init function cannot be
// published, so the wrapper is the cross-TU interface instead: the defining
// translation unit emits it and every other one imports it.  Check that the
// two models are the ones actually used, and that no wrapper is ever emitted
// for a guard variable.

// { dg-do compile { target c++11 } }
// { dg-require-effective-target tls }
// { dg-require-weak "" }
// { dg-options "-O1" }
// { dg-add-options tls }

// A variable with a single definition.
// { dg-final { scan-assembler "_ZTH1s" { target alias } } }
// { dg-final { scan-assembler-not "_ZTH1s" { target { ! alias } } } }
// { dg-final { scan-assembler "_ZTW1s" { target { ! alias } } } }

// A variable that may have no definition at run time: a reference to the
// wrapper has to be resolvable to nothing as well, so it is weak.
// { dg-final { scan-assembler "_ZTW1w" { target { ! alias } } } }

// A guard variable is not an interface symbol, so nothing publishes a
// wrapper for one, on any target.
// { dg-final { scan-assembler-not "_ZTW\[0-9\]+_ZGV" } }

int f ();

thread_local int s = f ();
__attribute__((weak)) thread_local int w = f ();

int
g ()
{
  return s + w;
}
