/* AArch64 asm definitions.
   Copyright (C) 2023-2026 Free Software Foundation, Inc.

   This file is part of GCC.

   GCC is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published
   by the Free Software Foundation; either version 3, or (at your
   option) any later version.

   GCC is distributed in the hope that it will be useful, but WITHOUT
   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
   or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
   License for more details.

   Under Section 7 of GPL version 3, you are granted additional
   permissions described in the GCC Runtime Library Exception, version
   3.1, as published by the Free Software Foundation.

   You should have received a copy of the GNU General Public License and
   a copy of the GCC Runtime Library Exception along with this program;
   see the files COPYING3 and COPYING.RUNTIME respectively.  If not, see
   <http://www.gnu.org/licenses/>.  */

#ifndef AARCH64_ASM_H
#define AARCH64_ASM_H

#include "auto-target.h"

/* Marking variant PCS symbol references is important for PLT calls
   otherwise it is for documenting the PCS in the symbol table.  */
#ifdef HAVE_AS_VARIANT_PCS
# define variant_pcs(name) .variant_pcs name
#else
# define variant_pcs(name)
#endif

/* GNU_PROPERTY_AARCH64_* macros from elf.h for use in asm code.  */
#define FEATURE_1_AND 0xc0000000
#define FEATURE_1_BTI 1
#define FEATURE_1_PAC 2
#define FEATURE_1_GCS 4

/* Supported features based on the code generation options.  */
#if defined(__ARM_FEATURE_BTI_DEFAULT)
# define BTI_FLAG FEATURE_1_BTI
# define BTI_C hint	34
#else
# define BTI_FLAG 0
# define BTI_C
#endif

#if __ARM_FEATURE_PAC_DEFAULT & 3
# define PAC_FLAG FEATURE_1_PAC
/* Assembler macros, not ';'-separated sequences, since ';' begins a comment
   on Mach-O (see ENTRY_ALIAS below).  */
.macro	PACIASPm
	hint	25
	.cfi_negate_ra_state
.endm
.macro	AUTIASPm
	hint	29
	.cfi_negate_ra_state
.endm
# define PACIASP PACIASPm
# define AUTIASP AUTIASPm
#else
# define PAC_FLAG 0
# define PACIASP
# define AUTIASP
#endif

#if __ARM_FEATURE_GCS_DEFAULT
# define GCS_FLAG FEATURE_1_GCS
#else
# define GCS_FLAG 0
#endif

#define PASTE2(a, b) PASTE2a(a, b)
#define PASTE2a(a, b) a ## b

#ifdef __USER_LABEL_PREFIX__
# define ASMNAME(name) PASTE2(__USER_LABEL_PREFIX__, name)
#else
# define ASMNAME(name) name
#endif

#ifdef __ELF__
#define L(label) .L ## label
#define HIDDEN(name) .hidden name
#define GLOBAL(name) .global name
#define SYMBOL_SIZE(name) .size name, .-name
#define SYMBOL_TYPE(name, _type) .type name, _type
#define PAGE_BASE(name) name
#define PAGE_OFFSET(name) :lo12:name
#elif __APPLE__
#define L(label) L ## label
#define HIDDEN(name) .private_extern name
#define GLOBAL(name) .globl name
#define SYMBOL_SIZE(name)
#define SYMBOL_TYPE(name, _type)
#define PAGE_BASE(name) name@PAGE
#define PAGE_OFFSET(name) name@PAGEOFF
#else
#define L(label) .L ## label
#define HIDDEN(name)
#define GLOBAL(name) .global name
#define SYMBOL_SIZE(name)
#define SYMBOL_TYPE(name, _type)
#define PAGE_BASE(name) name
#define PAGE_OFFSET(name) :lo12:name
#endif

#define GNU_PROPERTY(type, value)	\
  .section .note.gnu.property, "a";	\
  .p2align 3;				\
  .word 4;				\
  .word 16;				\
  .word 5;				\
  .asciz "GNU";				\
  .word type;				\
  .word 4;				\
  .word value;				\
  .word 0;				\
  .previous

#ifdef __ARM_BUILDATTR64_FV
/* Add AArch64 feature bits build attributes.  */
# define FEATURE_1_AND_MARK(value)					\
    .aeabi_subsection aeabi_feature_and_bits, optional, ULEB128;	\
    .if ((value) & FEATURE_1_BTI);					\
    .aeabi_attribute Tag_Feature_BTI, 1;				\
    .else;								\
    .aeabi_attribute Tag_Feature_BTI, 0;				\
    .endif;								\
    .if ((value) & FEATURE_1_PAC);					\
    .aeabi_attribute Tag_Feature_PAC, 1;				\
    .else;								\
    .aeabi_attribute Tag_Feature_PAC, 0;				\
    .endif;								\
    .if ((value) & FEATURE_1_GCS);					\
    .aeabi_attribute Tag_Feature_GCS, 1;				\
    .else;								\
    .aeabi_attribute Tag_Feature_GCS, 0;				\
    .endif;
#else
/* Add a NT_GNU_PROPERTY_TYPE_0 note.  */
# define FEATURE_1_AND_MARK(value) GNU_PROPERTY (FEATURE_1_AND, value)
#endif

#if defined(__linux__) || defined(__FreeBSD__)
/* Do not require executable stack.  */
.section .note.GNU-stack, "", %progbits
.previous

/* Add marking if built with branch protection.  */
# if (BTI_FLAG|PAC_FLAG|GCS_FLAG) != 0
FEATURE_1_AND_MARK (BTI_FLAG|PAC_FLAG|GCS_FLAG)
# endif
#endif

/* Use an assembler macro rather than a ';'-separated sequence: on Mach-O
   targets ';' begins a comment, so the label would be swallowed and the
   symbol declared but never defined.  ENTRY below takes the same approach.  */
.macro	ENTRY_ALIASm, name
	GLOBAL (\name)
	SYMBOL_TYPE(\name, %function)
\name:
.endm

# define ENTRY_ALIAS(name) ENTRY_ALIASm name

.macro	ENTRY_ALIGNP2m, name, align
	.text
	.p2align \align
	GLOBAL (\name)
	SYMBOL_TYPE(\name, %function)
\name:
	.cfi_startproc
	BTI_C
.endm

#define ENTRY(name) ENTRY_ALIGNP2m name, 4

.macro	ENDm, name
	.cfi_endproc
	SYMBOL_SIZE (\name)
.endm

#define END(name) ENDm name
#endif
