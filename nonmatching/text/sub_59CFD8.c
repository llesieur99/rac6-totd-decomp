/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two affine expressions, a lane-wise minimum and a vector comparison.
 * The lane types, input layouts and return type remain hypotheses.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0059CFD8
 * Extent   : 0x0059CFD8 .. 0x0059D068 (144 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Parked. The first differing word is at 0x59D060 (+136).
 * The disc keeps the low bit of the result. This source sign-extends
 * the low word. The comparison and all other words agree.
 * Reopen with evidence for the caller's boolean or mask type.
 *     python tools/verify_bodies.py --disc-only --src nonmatching/text \
 *         sub_59CFD8.c
 */

typedef vector float V;
_Bool sub_59CFD8(const V *data, const V *v)
{
    const V *a = data + 8;
    const V *b = data + 12;
    V zero = {0, 0, 0, 0};
    V s0 = __builtin_vec_splat(*v, 0);
    V s1 = __builtin_vec_splat(*v, 1);
    V s2 = __builtin_vec_splat(*v, 2);
    V a0 = __builtin_vec_madd(s0, a[0], a[3]);
    V a1 = __builtin_vec_madd(s1, a[1], a0);
    V a2 = __builtin_vec_madd(s2, a[2], a1);
    V b0 = __builtin_vec_madd(s0, b[0], b[3]);
    V b1 = __builtin_vec_madd(s1, b[1], b0);
    V b2 = __builtin_vec_madd(s2, b[2], b1);
    V lower = __builtin_vec_min(a2, b2);
    return __builtin_altivec_vcmpgefp_p(2, lower, zero);
}
