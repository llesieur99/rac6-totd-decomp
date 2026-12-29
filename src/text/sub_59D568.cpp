/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Test whether all four lanes of the minimum of two affine expressions
 * reach the negated fourth input lane. On success, also report the
 * comparison with the positive fourth lane.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_59D568`
 * Address  : 0x0059D568
 * Extent   : 0x0059D568 .. 0x0059D620 (184 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_59D568.cpp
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

typedef vector float V;

extern "C" unsigned int sub_59D568(const V *data,
                                   const V *v,
                                   unsigned int *out)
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
    if (__builtin_altivec_vcmpgefp_p(2, lower, zero - s3) != 0) {
        *out = __builtin_altivec_vcmpgefp_p(2, lower, s3);
        return 1;
    }
    *out = 0;
    return 0;
}
