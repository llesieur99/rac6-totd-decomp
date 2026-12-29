/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Scan pairs of coefficient blocks at a stride of 256 bytes. Take the lane-
 * wise maximum of both transformed points in each block. A hit returns one.
 * On a miss, the low bit at byte 124 ends the scan before advancing. The
 * extent includes four bytes of alignment.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_599F98`
 * Address  : 0x00599F98
 * Extent   : 0x00599F98 .. 0x0059A080 (232 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A7E28 (disc)
 * Global   : `g_10674E80`, at 0x10674E80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_599F98.cpp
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

extern struct Entry g_10674E80[];

extern "C" unsigned int sub_599F98(const V *v, const V *w)
{
    const struct Entry *p = g_10674E80;
    V zero = {0, 0, 0, 0};
    V s0 = __builtin_vec_splat(*v, 0);
    V s1 = __builtin_vec_splat(*v, 1);
    V s2 = __builtin_vec_splat(*v, 2);
    V t0 = __builtin_vec_splat(*w, 0);
    V t1 = __builtin_vec_splat(*w, 1);
    V t2 = __builtin_vec_splat(*w, 2);
    unsigned int hit;
    for (;;) {
        const V *a = p->a;
        const union Block *block = &p->b;
        const V *b = block->vectors;
        V a2 = __builtin_vec_madd(s2, __builtin_vec_ld(32, a),
            __builtin_vec_madd(s1, __builtin_vec_ld(16, a),
                __builtin_vec_madd(s0, __builtin_vec_ld(0, a),
                                   __builtin_vec_ld(48, a))));
        V b2 = __builtin_vec_madd(s2, __builtin_vec_ld(32, b),
            __builtin_vec_madd(s1, __builtin_vec_ld(16, b),
                __builtin_vec_madd(s0, __builtin_vec_ld(0, b),
                                   __builtin_vec_ld(48, b))));
        V c2 = __builtin_vec_madd(t2, __builtin_vec_ld(32, a),
            __builtin_vec_madd(t1, __builtin_vec_ld(16, a),
                __builtin_vec_madd(t0, __builtin_vec_ld(0, a),
                                   __builtin_vec_ld(48, a))));
        V d2 = __builtin_vec_madd(t2, __builtin_vec_ld(32, b),
            __builtin_vec_madd(t1, __builtin_vec_ld(16, b),
                __builtin_vec_madd(t0, __builtin_vec_ld(0, b),
                                   __builtin_vec_ld(48, b))));
        V lower = __builtin_vec_min(__builtin_vec_max(a2, c2),
                                    __builtin_vec_max(b2, d2));
        hit = __builtin_altivec_vcmpgefp_p(2, lower, zero) != 0;
        if (hit)
            return 1;
        if (block->words[15] & 1)
            break;
        ++p;
    }
    return hit;
}
