# The Darwin ABI (darwinpcs) for AArch64 (Arm64) Mach-O

## Introduction.

This describes the Darwin PCS (darwinpcs) as implemented in GCC.

Base information is taken from:

[1] [ARM IHI 0055B : AAPCS64 (current through AArch64 ABI release 1.0, dated 22nd May 2013)](http://infocenter.arm.com/help/topic/com.arm.doc.ihi0055b/IHI0055B_aapcs64.pdf)

[2] [Apple iOS document : darwinpcs](https://developer.apple.com/library/archive/documentation/Xcode/Conceptual/iPhoneOSABIReference/Articles/ARM64FunctionCallingConventions.html#//apple_ref/doc/uid/TP40013702-SW1)

[3] [The LLVM backend for Mach-O/arm64 from GIT (LLVM-12 was used initially).](https://github.com/llvm/llvm-project.git)

## Terminology

**Darwin** is the kernel used for macOS (10/OSX and 11) and iOS (all versions,
so far).

**Mach-O** is the file format used for object files and DSOs, including executables
on Darwin platforms (to some extent, the two names are interchangeable in
describing rules applicable to a back end).

The `AArch64` port for Darwin is known as `arm64` (`arm64` is synonymous with
`aarch64` for Darwin in GCC).   There is an ILP32 variant, `arm64_32` (not yet
considered in detail or handled by these branches).

There are three main technical sections

* Part 1 which describes the darwinpcs deviations from AAPCS64.

   This is a primarily cross-reference between [2] and [1].

* Part 2 contains additional pertinent information.

   Some is recorded in [2] but most is determined from generic Darwin/Mach-O
   rules and the implementation [3].

* Part 3 contains GCC implementation notes, additions and undocumented
  differences.

   GCC implements some features not available in the host tools which are
   based on LLVM/clang.

   GCC does not yet support all parts of the darwinpcs as written here.

**Note** Since a macOS or iOS system is built with a toolchain based on [3],
that sets the de facto ABI.  Therefore, the ABI as implemented by the XCode
version appropriate to a given OS release shall take precedence over version(s)
described in the referenced documents in the event of discrepancy.

## PART 1 - AAPCS64 and darwinpcs.

### Outline

Darwin PCS Differences from AAPCS64.

The intent of these notes are to match the differences described in [2] against
the section numbers and rule designations of [1] since the AArch64 port code
uses the rule designations in comments.

The organisation of these notes is by section heading of [1].

[2] Refers to the darwinpcs as "iOS" which was the first Darwin OS variant
implementing it, however it is stated (albeit unofficially?) that Arm64 macOS
will adopt the same ABI and is expected to be able to execute iOS executables.

So, for the present, 'iOS' is considered to be equivalent to 'macOS'
(generically 'Darwin').

In the text from [2] the expression "generic procedure call standard" refers
to the AAPCS64 [1].

Darwin PCS rules are designated `D.N` below.

### AAPCS64 Section 1.

No amendments.

### AAPCS64 Section 2.

No amendments.

### AAPCS64 Section 3.

No amendments.

The darwinpcs is non-conforming with the aapcs64 in the areas described below.

### AAPCS64 Section 4.

No amendments

but note:
* Darwin's `char` and `wchar_t` are both signed.
* Where applicable, the `__fp16 type` is `IEEE754-2008` format.

### AAPCS64 Section 5.

5.1 Machine Registers
5.1.1 General-purpose Registers

`D.5` Darwin reserves `x18` as the platform register (as permitted).

5.2 Processes, Memory and the Stack
5.2.3 The Frame Pointer

`D.12` From [2] : The frame pointer register (x29) must always address a valid
frame record, although some functions—such as leaf functions or tail
calls—may elect not to create an entry in this list.

This corresponds to the first bullet and is conforming.  It implies that Darwin
should warn if the user tries to use an option that omits the FP.

5.4 Parameter Passing
5.4.2 Parameter Passing Rules

`D.1` From [2] : Empty struct types are ignored for parameter-passing purposes.
This behavior applies to the GNU extension in C and, where permitted by the
language, in C++.

It is noted that this might not correspond to any specific rule - but,
presumably, needs to be applied in marshalling arguments.

`D.2` From [2] : In the generic procedure call standard, all function arguments
passed on the stack consume slots in multiples of 8 bytes. In iOS, this
requirement is dropped, and values consume only the space required.   Padding
is still inserted on the stack to satisfy arguments’ alignment requirements.

`D.3` From [2] : The general ABI specifies that it is the callee’s responsibility
to sign or zero-extend arguments having fewer than 32 bits, and that unused bits
in a register are unspecified. In iOS, however, the caller must perform such
extensions, up to 32 bits.  This apparently conflicts with the `D.2` above and
thus can only be applied to values passed in registers?

(notwithstanding C rules for widening).

`D.4` From [2] : The generic procedure call standard requires that arguments
with 16-byte alignment passed in integer registers begin at an even-numbered
xN, skipping a previous odd-numbered xN if necessary. The iOS ABI drops this
requirement.

`D.8` - `D.11`, `D.14`, `D.15`, `D.17b` and `D.18b`: rules that are not in [2]
but are what clang does (and so are part of the ABI); see PART 3, "Undocumented
ABI differences".

#### Variadic Functions

`D.7` From [2]:
The iOS ABI for functions that take a variable number of arguments is entirely
different from the generic version.

Stages A and B of the generic procedure call standard are performed as usual.
in particular, even variadic aggregates larger than 16 bytes are passed via a
reference to temporary memory allocated by the caller. After that, the fixed
arguments are allocated to registers and stack slots as usual in iOS.

The NSRN(*sic*) (?NSAA was intended?) is then rounded up to the next multiple
of 8 bytes, and each variadic argument is assigned to the appropriate number
of 8-byte stack slots.

The C language requires arguments smaller than int to be promoted before a call,
but beyond that, unused bytes on the stack are not specified by the darwinpcs.

(see section 7) As a result of this change, the type va_list is an alias for
char * rather than for the struct type specified in the generic PCS.
It is also not in the std namespace when compiling C++ code.

#### Stage A

No Changes.

#### Stage B

No changes.

#### Stage C

Insert C.6.5 `D.3`
If the argument is an Integral or Pointer Type, the size of the argument is
less than 4 bytes and the NGRN is less than 8, the argument is sign or zero-
extended as appropriate to 4 bytes.

C.8 Delete rule per `D.4`

C.12
`D.2` Amend to:
The NSAA is rounded up to Natural Alignment of the argument’s type.

C.14 Delete rule per `D.2`

From the observations section:
"Both before and after the layout of each argument, then NSAA will have a
 minimum alignment of 8."  This no longer applies.

### AAPCS64 Section 6.

No changes (noting that the `__fp16` type is `IEEE754-2008` format.)

### AAPCS64 Section 7.

7.1 Data Types
7.1.1 Arithmetic Types

Table 3 is amended thus.

| C/C++ Type | Machine Type | Notes |
| --- | --- | --- |
| char | signed byte | compatible with other Darwin variants  |
| wchar_t | int | ditto |

`D.13` **The size of long double (and by implication the _Imaginary and
_Complex C99 variants) is set to be the same as double.**

GCC implements this: long double is 64 bits, with the format of double, and
it mangles as 'e' (as with the platform compiler).


7.1.4 Additional Types

Table 5 is amended to reflect the different variadic function rules.

`D.6` The type `va_list` is an alias for `char *`, and is _not_ presented in
`std::` for C++.

7.2 Argument Passing Conventions

Possibly, might require adjustment for `D.3`?

## PART 2 - Other platform information

### Additional comments from [2]

#### Red Zone

The ARM64 iOS red zone consists of the 128 bytes immediately below the stack
pointer sp. As with the x86-64 ABI, the operating system has committed not to
modify these bytes during exceptions. User-mode programs can rely on them not
to change unexpectedly, and can potentially make use of the space for local
variables.

In some circumstances, this approach can save an sp-update instruction on
function entry and exit.

At present, it seems, that there's no port using a red zone for AArch64, and
there's no implementation - so this optimisation opportunity will be unused
at least initially.  TODO.

#### Divergences from the Generic C++ ABI

The generic ARM64 C++ ABI is specified in C++ Application Binary Interface
Standard for the ARM 64-bit architecture, which is in turn based on the
Itanium C++ ABI used by many UNIX-like systems.

Some sections are ELF-specific and not applicable to the underlying object
format used by iOS. There are, however, some significant differences from
these specifications in iOS.

##### Name Mangling

When compiling C++ code, types get incorporated into the names of functions
in a process referred to as “mangling.” The iOS ABI differs from the generic
specification in the following small ways.

Because `va_list` is an alias for `char *`, it is mangled in the same way—as
`Pc` instead of `St9__va_list` (Section 7).

`D.18a` NEON vector types are mangled in the same way as their 32-bit ARM
counterparts, rather than using the 64-bit scheme. For example, iOS uses
`17__simd128_int32_t` instead of the generic `11__Int32x4_t`.
**TODO: GCC does not yet do this for a `const` or `volatile` vector type.**

##### Other Itanium Divergences

In the generic ABI, empty structs are treated as aggregates with a single byte
member for parameter passing. In iOS, however, they are ignored unless they
have a nontrivial destructor or copy-constructor. If they do have such
functions, they are considered as aggregates with one byte member in the
generic manner.

`D.16` As with the ARM 32-bit C++ ABI, iOS requires the complete-object (C1)
and base-object (C2) constructors to return this to their callers. Similarly,
the complete object (D1) and base object (D2) destructors return this. This
requirement is not made by the generic ARM64 C++ ABI.

`D.17a` In the generic C++ ABI, array cookies change their size and alignment
according to the type being allocated. As with the 32-bit ARM, iOS provides a
fixed layout of two size_t words, with no extra alignment requirements.

The words are the element size followed by the number of elements.  See `D.17b`
(PART 3) for element types with an alignment of more than 16 bytes.

In iOS, object initialization guards are nominally `uint64_t` rather than
`int64_t`.
This affects the prototypes of the functions `__cxa_guard_acquire`,
`__cxa_guard_release` and `__cxa_guard_abort`.

In the generic ARM64 ABI, function pointers whose type differ only in being
extern "C" or extern "C++" are interchangeable. This is not the case in iOS.

### Undocumented items

* The platform ABI contains provisions for the Swift language.  GCC has no
Swift front end, so they are not implemented (but any registers they reserve
should still be handled correctly).

* Darwin user-space code is always PIC (equivalent to -fPIC).  The PIC options
do not change the generated code, and the code model does not depend on them.

* Kernel code (-mkernel, -fapple-kext) is not supported.

The following symbol kinds always have a GOT indirection:

* undefined external
* weak [not hidden]
* common

More generally, any symbol that does not bind locally is accessed through the
GOT.  Other symbols, and constant pool entries, are addressed PC-relative
(`@PAGE` / `@PAGEOFF`).

### Darwin code models

* TINY is _not_ supported.
* SMALL is supported (the default).
* LARGE is not supported yet.  Accessing symbols through the GOT, as ELF
  does for the large model with PIC, would be correct, but the linker
  replaces GOT indirections with direct accesses even when the target is out
  of range of a direct access.  A different scheme is needed (TODO); a fixed
  linker would not help existing OS releases.

### Darwin arm64 TLS

Darwin has a single TLS model, thread-local variables (TLV).  Each variable
has a descriptor.  An access loads the descriptor's address (`@TLVPPAGE` /
`@TLVPPAGEOFF`) and calls the function that the descriptor holds, which returns
the variable's address.  That is closest to the ELF TLS-descriptor form of the
general-dynamic model.

GCC does not implement it; on Darwin it uses emulated TLS.

### Generic Darwin/Mach-O Comments for people familiar with ELF.

Darwin
* does _not_ support symbol aliases
* supports visibility - default and hidden.
* Has a "for linker only" symbol visibility.

   Such symbols are visible to the static linker (`ld64`), but not externally.
  These are used to support the Mach-O "subsections_by_symbol" linker mode
  (default for > 10years).  Any symbol that is not 'global' and does not begin
  with 'L' (the local symbol designation) is counted as 'linker visible'.

* does _not_ support 'static' code in the user space
   Everything needs to be invoked using the dynamic linker (`dyld`).  There is
  neither crt0.o nor a static edition of libc.

### Darwin Relocations and Assembler syntax

* `Mach-O` for `Arm64` uses a reduced set of relocations c.f. the ELF set.

   There are only 11 entries but the relocation format allows for multiple sizes
(1, 2, 4, 8) where that's appropriate, and for ancillary data (e.g. a scale),
so the actual number of permutations is larger.

* Generally, Darwin supports relocations of the form A - B + signed const

   A must be known (i.e. defined in the current TU).

* `Mach-O` for `Arm64` has postfix assembler syntax.

   Where there's an assembly language representation for the relocation type
   it appears after the name: e.g. `foo@PAGE` where ELF has a bare `foo` as
   the `adrp` operand, and `foo@GOTPAGE` where ELF has `:got:foo`.

#### Relocs list

For pointers (no source representation).

`ARM64_RELOC_UNSIGNED = 0`

Must be followed by an `ARM64_RELOC_UNSIGNED`

`ARM64_RELOC_SUBTRACTOR = 1`

A B/BL instruction with 26-bit displacement.
(no source representation)

`ARM64_RELOC_BRANCH26 = 2`

PC-rel distance to page of target [adrp].

`foo@PAGE`

`ARM64_RELOC_PAGE21 = 3`

Offset within page, scaled by r_length [add imm, ld/st].

`foo@PAGEOFF`

`ARM64_RELOC_PAGEOFF12 = 4`

PC-rel distance to page of GOT slot [adrp].

`foo@GOTPAGE`
`ARM64_RELOC_GOT_LOAD_PAGE21 = 5`

Offset within page of GOT slot, scaled by r_length [add imm, ld/st].

`foo@GOTPAGEOFF`

`ARM64_RELOC_GOT_LOAD_PAGEOFF12 = 6`


For pointers to GOT slots.
(4 and 8 byte versions)

`foo@GOT`

`ARM64_RELOC_POINTER_TO_GOT = 7`


PC-rel distance to page of TLVP slot [adrp].

`foo@TLVPPAGE`

`ARM64_RELOC_TLVP_LOAD_PAGE21 = 8`

Offset within page of TLVP slot, scaled by r_length [add imm, ld/st].

`foo@TLVPPAGEOFF`

`ARM64_RELOC_TLVP_LOAD_PAGEOFF12 = 9`

Must be followed by `ARM64_RELOC_PAGE21` or `ARM64_RELOC_PAGEOFF12`.
(no source representation)

The addend is a signed 24bit quantity (+/- 8M range).

`ARM64_RELOC_ADDEND = 10`

## PART 3 - GCC implementation notes, additions and undocumented differences.

In practice, clang (as shipped by Apple) defines the macOS ABI: where clang's
behaviour and the written specifications [1], [2] disagree, clang wins.

### Implementation notes

* `D.3`: narrow named integer arguments passed in registers are promoted by the
  caller; values passed on the stack keep their natural size and alignment.

* Nested functions (used from C, and to implement parts of Ada and Fortran)
  need a static chain register; this is `x9`.  `x18` is reserved to the
  platform, and `x16` and `x17` can be changed by symbol stubs and by support
  routines called from a function prologue, before the chain has been saved.
  Trampolines are provided by a heap-based table, since the stack is not
  executable.  The functions that create them are weak and are shared by all
  the images in a process, so every image must use the same register.

### GCC types that clang does not provide

Where GCC provides a type that clang does not, there is no Darwin divergence
to inherit, so GCC follows AAPCS64 [1] for it.

Informally, it is believed that Apple would follow AAPCS64 if new types were
added to clang (discussed in connection with `__float128`), so following
it in such cases avoids creating an ABI that clang would later contradict.

* `__float128` / `_Float128`: IEEE 754 binary128, implemented in software;
  passed and returned as AAPCS64 specifies for quad-precision values.

* The FP8 types (`__mfp8` and the `mfloat8` vector types): passed and returned
  as AAPCS64 specifies, in SIMD registers; `__mfp8` is not promoted.

### Undocumented ABI differences

These rules are not covered by [2], but they are what clang does, and so they
are part of the informal ABI.

* `D.8` Generic vectors smaller than 8 bytes are returned in `v0`.  A vector
  with one element is returned in the low element (`b0`, `h0` or `s0`), and a
  floating-point vector in the low bits, as it is laid out in memory (e.g. two
  `_Float16` elements in `s0`).  An integer vector with more than one element
  is widened to 64 bits: two `char` or two `short` elements become two 32-bit
  lanes, four `char` elements become four 16-bit lanes; the bits outside the
  elements are unspecified.
  **TODO: GCC does not yet implement the widened (multi-element integer) case.**

* `D.9` Unnamed bit-fields do not contribute to the alignment of the containing
  structure, whether zero-width or not; named bit-fields do.  A zero-width
  bit-field still moves the next field to a boundary of its declared type.
  For example `struct { char x; long long :0; char y; }` is 9 bytes with
  alignment 1 (AAPCS64 [1] gives 16 bytes with alignment 8), and
  `struct { char x; int :5; char y; }` is 3 bytes with alignment 1.

* `D.10` Empty and zero-length members, in determining whether an aggregate
  is a homogeneous floating-point aggregate (HFA):

  * `D.10a` An aggregate with a zero-length array member (a GNU extension) is
    not an HFA, wherever the member is and whatever its element type; e.g.
    `struct { char b[0]; _Complex double c; }` is passed and returned in
    `x0`/`x1`, not `d0`/`d1`, and `struct { float a[0]; float c; }` in `w0`,
    not `s0`.  This applies to unions too.

  * `D.10b` An empty struct member that occupies no storage does not have this
    effect (`D.1`).  In C++ an empty class member that occupies storage leaves
    padding, so the aggregate is not an HFA: `struct { X x; float a; }`, with
    `struct X {}`, is passed in `x0`.

  * `D.10c` In C++, a union member of empty class type, or a non-zero-length
    array of such, is ignored; e.g. `union { X x; float a; }` is passed in
    `s0`.  A member whose class merely contains an empty class is not ignored:
    `union { struct { X x; } s; float a; }` is passed in `w0`.

* `D.11` A generic vector smaller than 8 bytes is passed as if it were a 32-bit
  integer: in a `W` register, whatever its element type, or on the stack in 4
  bytes with 4-byte alignment.  As an unnamed argument it occupies an 8-byte
  slot, like any other unnamed argument.

* `D.14` In determining whether an aggregate is a homogeneous floating-point
  aggregate (HFA), `__bf16` is a floating-point base type, and the same base
  type as `_Float16`; e.g. `struct { __bf16 a, b; }` and
  `struct { __bf16 a; _Float16 b; }` are passed and returned in `h0`/`h1`,
  while `struct { __bf16 a; float b; }` is passed in `x0`.

* `D.15` Placement of named arguments passed on the stack, qualifying `D.2`
  (for unnamed arguments see `D.7`, for small vectors `D.11`).  Whether an
  aggregate is homogeneous follows `D.10` and `D.14`.

  * `D.15a` Unions, structures that are not homogeneous aggregates, and
    complex integer types start a new 8-byte slot and occupy whole 8-byte
    slots, unless they have zero size; e.g. for
    `f (9×int, union { char a; short b; }, char)` the `char` is at sp+16.

  * `D.15b` Complex floating-point types are packed like the equivalent
    homogeneous aggregate, at their natural alignment: after a `float` on
    the stack a `_Complex float` is at sp+4, and after a `_Float16` a
    `_Complex _Float16` is at sp+2.

* `D.17b` The array cookie (`D.17a`) for an element type with an alignment of
  more than 16 bytes is as large as that alignment, with the two words at the
  start of it.

* `D.18b` `poly64_t` is mangled as `y` (`unsigned long long`), instead of `m`
  (`unsigned long`).

## End.
