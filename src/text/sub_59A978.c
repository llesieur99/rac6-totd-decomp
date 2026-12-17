/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Scan pairs of coefficient blocks at a stride of 256 bytes. A hit returns
 * one. On a miss, the low bit at byte 124 ends the scan before advancing.
 * The extent includes four bytes of alignment.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0059A978
 * Extent   : 0x0059A978 .. 0x0059AA38 (192 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A7E28 (disc)
 * Global   : `g_10674E80`, at 0x10674E80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_59A978.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 */

#include "vector_blocks.h"

extern struct Entry g_10674E80[];

unsigned int sub_59A978(const V *v)
{
    const struct Entry *p = g_10674E80;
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
        V a2 = __builtin_vec_madd(s2, a[2],
            __builtin_vec_madd(s1, a[1],
                __builtin_vec_madd(s0, a[0], a[3])));
        V b2 = __builtin_vec_madd(s2, b[2],
            __builtin_vec_madd(s1, b[1],
                __builtin_vec_madd(s0, b[0], b[3])));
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
