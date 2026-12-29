/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Test a pair of coefficient blocks in the indexed record. The threshold is
 * the negated fourth lane.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0059AB48
 * Extent   : 0x0059AB48 .. 0x0059ABE8 (160 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A7E28 (disc)
 * Global   : `g_10674E80`, at 0x10674E80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_59AB48.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

#include "vector_blocks.h"

extern struct Entry g_10674E80[];

unsigned char sub_59AB48(int index, const V *v)
{
    V zero = {0, 0, 0, 0};
    V s0 = __builtin_vec_splat(*v, 0);
    V s1 = __builtin_vec_splat(*v, 1);
    V s2 = __builtin_vec_splat(*v, 2);
    V s3 = __builtin_vec_splat(*v, 3);
    const struct Entry *p = &g_10674E80[index];
    const V *a = p->a;
    const V *b = p->b.vectors;
    V a2 = __builtin_vec_madd(s2, a[2],
        __builtin_vec_madd(s1, a[1],
            __builtin_vec_madd(s0, a[0], a[3])));
    V b2 = __builtin_vec_madd(s2, b[2],
        __builtin_vec_madd(s1, b[1],
            __builtin_vec_madd(s0, b[0], b[3])));
    V lower = __builtin_vec_min(a2, b2);
    return __builtin_altivec_vcmpgefp_p(2, lower, zero - s3) != 0;
}
