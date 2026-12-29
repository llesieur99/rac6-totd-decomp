/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Scan pairs of coefficient blocks at a stride of 256 bytes. A hit returns
 * one. On a miss, the low bit at byte 124 ends the scan before advancing.
 * The extent includes four bytes of alignment.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_6178D8`
 * Address  : 0x006178D8
 * Extent   : 0x006178D8 .. 0x00617998 (192 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9208 (disc)
 * Global   : `g_106EE7FC`, at 0x106EE7FC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6178D8.cpp
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 *
 * The file is C++, as the game's own files are where this function lies:
 * classes and their destructors are found all around it, and the source
 * names the executable keeps end in `.cpp`.  The code does not show it:
 * the same statements in C give the same bytes (docs/COMPILER.md, the
 * language of the game's files).
 *
 * `extern "C"` keeps the aliases as the symbols the gate places; the
 * authors' names, and their parameters' types, are not known.
 * `-fno-exceptions` keeps the file from naming the exception runtime, and
 * `-ffunction-sections` places the function; neither is measured on the
 * code.
 */

#include "vector_blocks.h"

extern struct Entry *g_106EE7FC;

extern "C" unsigned int sub_6178D8(const V *v)
{
    const struct Entry *p = g_106EE7FC;
    V zero = {0, 0, 0, 0};
    V s0 = __builtin_vec_splat(*v, 0);
    V s1 = __builtin_vec_splat(*v, 1);
    V s2 = __builtin_vec_splat(*v, 2);
    V s3 = __builtin_vec_splat(*v, 3);
    unsigned int hit;
    for (;;) {
        const V *a = p->a;
        const union Block *block = &p->b;
        const V *b = block->vectors;
        V a0 = __builtin_vec_madd(s0, a[0], a[3]);
        V a1 = __builtin_vec_madd(s1, a[1], a0);
        V a2 = __builtin_vec_madd(s2, a[2], a1);
        V b0 = __builtin_vec_madd(s0, b[0], b[3]);
        V b1 = __builtin_vec_madd(s1, b[1], b0);
        V b2 = __builtin_vec_madd(s2, b[2], b1);
        V lower = __builtin_vec_min(a2, b2);
        hit = __builtin_altivec_vcmpgefp_p(2, lower, zero - s3) != 0;
        if (hit)
            return 1;
        if (block->words[15] & 1)
            break;
        ++p;
    }
    return hit;
}
