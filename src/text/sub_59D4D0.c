/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Test whether all four lanes of the minimum of two affine expressions
 * reach the negated fourth input lane. The low-bit result is modelled with
 * an unsigned char. Its original width is unknown.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0059D4D0
 * Extent   : 0x0059D4D0 .. 0x0059D568 (152 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_59D4D0.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

typedef vector float V;

unsigned char sub_59D4D0(const V *data, const V *v)
{
    const V *a = data + 8;
    const V *b = data + 12;
    V zero = {0, 0, 0, 0};
    V s0 = __builtin_vec_splat(*v, 0);
    V s1 = __builtin_vec_splat(*v, 1);
    V s2 = __builtin_vec_splat(*v, 2);
    V s3 = __builtin_vec_splat(*v, 3);
    V a0 = __builtin_vec_madd(s0, a[0], a[3]);
    V a1 = __builtin_vec_madd(s1, a[1], a0);
    V a2 = __builtin_vec_madd(s2, a[2], a1);
    V b0 = __builtin_vec_madd(s0, b[0], b[3]);
    V b1 = __builtin_vec_madd(s1, b[1], b0);
    V b2 = __builtin_vec_madd(s2, b[2], b1);
    V lower = __builtin_vec_min(a2, b2);
    return __builtin_altivec_vcmpgefp_p(2, lower, zero - s3) != 0;
}
