/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_59ED90`
 * Address  : 0x0059ED90
 * Extent   : 0x0059ED90 .. 0x0059F088 (760 bytes, 190 instructions)
 * Symbol   : `sub_59F088`
 * Address  : 0x0059F088
 * Extent   : 0x0059F088 .. 0x0059F0B0 (40 bytes, 10 instructions)
 * Symbol   : `sub_59F0B0`
 * Address  : 0x0059F0B0
 * Extent   : 0x0059F0B0 .. 0x0059F0BC (12 bytes, 3 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A7E5C, 0x008A7E64, 0x008A7E84, 0x008A7E88,
 *            0x008A7E8C, 0x008A7E90, 0x008A7E94, 0x008A7E98,
 *            0x008A7E9C, 0x008A7EA0, 0x008A7EA4, 0x008A7EA8,
 *            0x008A7EAC, 0x008A7EB0, 0x008A7EB4, 0x008A7EB8,
 *            0x008A7EBC, 0x008A7EC0, 0x008A7EC4, 0x008A7EC8,
 *            0x008A7ECC, 0x008A7ED0, 0x008A7ED4, 0x008A7ED8,
 *            0x008A7EDC, 0x008A7EE0, 0x008A7EE4, 0x008A7EE8,
 *            0x008A7EEC, 0x008A7EF0 (disc)
 * Global   : `g_101443F8`, at 0x101443F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 812 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_59ED90`: pow(x, y) through four-lane log2 and exp2, lane 0.
 * * `sub_59F088`: pow(x, 1 / (60 t)), or zero when 60 t is not positive.
 * * `sub_59F0B0`: pow(x, 60 t).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 3 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

typedef vector float V;
typedef vector signed int VI;
typedef vector unsigned int VU;

#define SPLAT_F(a) ((V){a, a, a, a})
#define SPLAT_I(a) ((VI){a, a, a, a})
#define SPLAT_U(a) ((VU){a, a, a, a})

extern "C" float g_101443F8;

static inline V splat(float x)
{
    float f[4] __attribute__((aligned(16))) = {x, x, x, x};
    return __builtin_vec_ld(0, f);
}

static inline V fabsf4(V x)
{
    return __builtin_vec_andc(x, (V)SPLAT_U(0x80000000u));
}

static inline V divf4(V a, V b)
{
    V zero = SPLAT_F(0.0f);
    V one = SPLAT_F(1.0f);
    V y0 = __builtin_vec_re(b);
    V z0 = __builtin_vec_madd(a, y0, zero);
    return __builtin_vec_madd(__builtin_vec_nmsub(b, y0, one), z0, z0);
}

static inline V log2f4(V x)
{
    VU expmask = SPLAT_U(0x7f800000u);
    VI e = __builtin_vec_add((VI)__builtin_vec_sr(__builtin_vec_and((VU)x, expmask), SPLAT_U(23u)), SPLAT_I(-126));
    V m = __builtin_vec_sel(x, SPLAT_F(0.5f), expmask);
    vector bool int low = __builtin_vec_cmpgt(SPLAT_F(0.70710677f), m);
    m = __builtin_vec_sel(m, __builtin_vec_add(m, m), low);
    e = __builtin_vec_sel(e, __builtin_vec_sub(e, __builtin_altivec_vspltisw(1)), low);
    V one = SPLAT_F(1.0f);
    V zero = SPLAT_F(0.0f);
    V f = __builtin_vec_sub(m, one);
    V q = divf4(f, __builtin_vec_add(m, one));
    V z = __builtin_vec_madd(q, q, zero);
    V p = __builtin_vec_madd(z, (V)SPLAT_U(0xbe990215u), (V)SPLAT_U(0xbeccae11u));
    p = __builtin_vec_madd(p, z, (V)SPLAT_U(0xbf2aaac0u));
    p = __builtin_vec_madd(p, z, f);
    V hi = __builtin_vec_madd(f, SPLAT_F(1.4426950f), __builtin_vec_ctf(e, 0));
    V lo = __builtin_vec_madd(__builtin_vec_madd(q, p, zero), SPLAT_F(-1.4426950f), zero);
    lo = __builtin_vec_madd(f, SPLAT_F(1.9259630e-8f), lo);
    return __builtin_vec_add(hi, lo);
}

static inline V exp2f4(V x)
{
    V zero = SPLAT_F(0.0f);
    VI sign = __builtin_vec_sra((VI)x, SPLAT_U(31u));
    V bias = __builtin_vec_andc((V)SPLAT_U(0x3f7fffffu), (V)sign);
    VI i = __builtin_vec_cts(__builtin_vec_add(x, bias), 0);
    V d = __builtin_vec_sub(__builtin_vec_ctf(i, 0), x);
    V z = __builtin_vec_madd(d, SPLAT_F(0.69314718f), zero);
    vector bool int over = __builtin_vec_cmpgt(x, (V)SPLAT_U(0x4300ffffu));
    vector bool int under = __builtin_vec_cmpgt(SPLAT_F(-126.0f), x);
    VI biased = __builtin_vec_add(i, SPLAT_I(126));
    V a = __builtin_vec_madd(z, (V)SPLAT_U(0xb9142e40u), (V)SPLAT_U(0x3aae4f6fu));
    V c = __builtin_vec_madd(z, a, (V)SPLAT_U(0xbc08026du));
    V h = __builtin_vec_madd(z, c, (V)SPLAT_U(0x3d2aa0e5u));
    V b = __builtin_vec_madd(z, (V)SPLAT_U(0xbe2aaa4fu), (V)SPLAT_U(0x3efffffdu));
    V e = __builtin_vec_madd(z, b, SPLAT_F(-1.0f));
    V l = __builtin_vec_madd(z, e, SPLAT_F(1.0f));
    V z2 = __builtin_vec_madd(z, z, zero);
    V z4 = __builtin_vec_madd(z2, z2, zero);
    V r = __builtin_vec_madd(z4, h, l);
    V s = (V)__builtin_vec_sl(biased, SPLAT_U(23u));
    V y = __builtin_vec_madd(r, s, zero);
    y = __builtin_vec_madd(r, s, y);
    y = __builtin_vec_sel(y, __builtin_vec_splats(g_101443F8), over);
    return __builtin_vec_sel(y, zero, under);
}

static inline V powf4(V x, V y)
{
    V zero = SPLAT_F(0.0f);
    vector bool int xneg = __builtin_vec_cmpgt(zero, x);
    vector bool int xzero = __builtin_vec_cmpeq(zero, x);
    VU odd = __builtin_vec_and(__builtin_vec_ctu(fabsf4(y), 0), SPLAT_U(1u));
    vector bool int yodd = __builtin_vec_cmpgt(odd, (VU)zero);
    V r = exp2f4(__builtin_vec_madd(y, log2f4(fabsf4(x)), zero));
    r = __builtin_vec_sel(r, __builtin_vec_or(r, (V)SPLAT_U(0x80000000u)), __builtin_vec_and(xneg, yodd));
    return __builtin_vec_sel(r, zero, xzero);
}

extern "C" float sub_59ED90(float x, float y)
{
    V r = powf4(splat(x), splat(y));
    V out;
    __builtin_vec_st(r, 0, (float *)&out);
    return *(float *)&out;
}

extern "C" float sub_59F088(float x, float t)
{
    float n = t * 60.0f;
    if (n > 0.0f)
        return sub_59ED90(x, 1.0f / n);
    return 0.0f;
}

extern "C" float sub_59F0B0(float x, float t)
{
    return sub_59ED90(x, t * 60.0f);
}
