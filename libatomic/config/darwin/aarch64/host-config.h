/* Copyright (C) 2026 Free Software Foundation, Inc.

   This file is part of the GNU Atomic Library (libatomic).

   Libatomic is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   Libatomic is distributed in the hope that it will be useful, but WITHOUT ANY
   WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
   FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
   more details.

   Under Section 7 of GPL version 3, you are granted additional
   permissions described in the GCC Runtime Library Exception, version
   3.1, as published by the Free Software Foundation.

   You should have received a copy of the GNU General Public License and
   a copy of the GCC Runtime Library Exception along with this program;
   see the files COPYING3 and COPYING.RUNTIME respectively.  If not, see
   <http://www.gnu.org/licenses/>.  */

/* All 128-bit atomic functions are defined in darwin/aarch64/atomic_16.S.  */
#if N == 16
# define DONE 1
# define IFUNC_ALT 1
#endif

/* Those functions are lock-free, and 16-byte loads are single LDPs (LSE2).
   So 16-byte accesses are lock-free, and the generic code implements
   smaller accesses that lie within one 16-byte block with them; it must not
   take a lock for those, since the 16-byte load does not.  */
#undef HAVE_ATOMIC_LDST_16
#define HAVE_ATOMIC_LDST_16 1
#undef FAST_ATOMIC_LDST_16
#define FAST_ATOMIC_LDST_16 1
#undef MAYBE_HAVE_ATOMIC_CAS_16
#define MAYBE_HAVE_ATOMIC_CAS_16 1

#include_next <host-config.h>
