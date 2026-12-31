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
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x0059FF00
 * Extent   : 0x0059FF00 .. 0x005A03D8 (1240 bytes, 310 instructions)
 * Symbol   : `_GLOBAL__I_g_10675280`
 * Address  : 0x005A03D8
 * Extent   : 0x005A03D8 .. 0x005A03E8 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A7E5C, 0x008A7EF4, 0x008A7EF8, 0x008A7EFC,
 *            0x008A7F00, 0x008A7F04, 0x008A7F08, 0x008A7F0C,
 *            0x008A7F10, 0x008A7F14, 0x008A7F18, 0x008A7F1C,
 *            0x008A7F20, 0x008A7F24 (disc)
 * BSS      : `g_10675280`, at 0x10675280 (disc), 816 bytes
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
 * of the European disc, 1256 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `_Z41__static_initialization_and_destruction_0ii` (sub_59FF00):
 *   constructs `g_10675280` when called with 1 and priority 0xFFFF.
 * * `_GLOBAL__I_g_10675280` (sub_5A03D8): calls it with those arguments.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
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

static inline V make4(float x, float y, float z, float w)
{
    float f[4] __attribute__((aligned(16))) = {0.0f, 0.0f, 0.0f, 0.0f};
    f[0] = x;
    f[1] = y;
    f[2] = z;
    f[3] = w;
    return __builtin_vec_ld(0, f);
}

static inline V splat4(float x)
{
    return make4(x, x, x, x);
}

struct Float4 {
    float x, y, z, w;
    void set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
} __attribute__((aligned(16)));

static inline void identity3(V *m)
{
    m[0] = make4(1.0f, 0.0f, 0.0f, 0.0f);
    m[1] = make4(0.0f, 1.0f, 0.0f, 0.0f);
    m[2] = make4(0.0f, 0.0f, 1.0f, 0.0f);
}

static inline void identity4(V *m)
{
    m[0] = make4(1.0f, 0.0f, 0.0f, 0.0f);
    m[1] = make4(0.0f, 1.0f, 0.0f, 0.0f);
    m[2] = make4(0.0f, 0.0f, 1.0f, 0.0f);
    m[3] = make4(0.0f, 0.0f, 0.0f, 1.0f);
}

static inline void diagonal3(Float4 *m, float d)
{
    m[0].set(d, 0.0f, 0.0f, 0.0f);
    m[1].set(0.0f, d, 0.0f, 0.0f);
    m[2].set(0.0f, 0.0f, d, 0.0f);
}

static inline void diagonal4(Float4 *m, float d)
{
    m[0].set(d, 0.0f, 0.0f, 0.0f);
    m[1].set(0.0f, d, 0.0f, 0.0f);
    m[2].set(0.0f, 0.0f, d, 0.0f);
    m[3].set(0.0f, 0.0f, 0.0f, d);
}

struct Constants {
    V unit3[3];
    V unit4[4];
    Float4 floatUnit3[3];
    Float4 floatUnit4[4];
    V sine[4];
    V cosine[4];
    V angleScale;
    V angleStep;
    Float4 zero0;
    Float4 zero1;
    Float4 one;
    Float4 axisW;
    Float4 gravity;
    Float4 identity[4];
    Float4 negative[4];
    Float4 zero3[3];
    Float4 zero4[4];
    Float4 lastUnit3[3];
    Float4 lastUnit4[4];

    Constants()
    {
        identity3(unit3);
        identity4(unit4);
        diagonal3(floatUnit3, 1.0f);
        diagonal4(floatUnit4, 1.0f);
        sine[0] = splat4(-0.16666667f);
        sine[1] = splat4(0.0083333338f);
        sine[2] = splat4(-0.00019841270f);
        sine[3] = splat4(2.7557319e-06f);
        cosine[0] = splat4(-0.5f);
        cosine[1] = splat4(0.041666668f);
        cosine[2] = splat4(-0.0013888889f);
        cosine[3] = splat4(2.4801588e-05f);
        angleScale = splat4(5.0929580f);
        angleStep = splat4(0.19634955f);
        zero0.set(0.0f, 0.0f, 0.0f, 0.0f);
        zero1.set(0.0f, 0.0f, 0.0f, 0.0f);
        one.set(1.0f, 1.0f, 1.0f, 1.0f);
        axisW.set(0.0f, 0.0f, 0.0f, 1.0f);
        gravity.set(0.0f, -9.8f, 0.0f, 0.0f);
        diagonal4(identity, 1.0f);
        diagonal4(negative, -1.0f);
        diagonal3(zero3, 0.0f);
        diagonal4(zero4, 0.0f);
        diagonal3(lastUnit3, 1.0f);
        diagonal4(lastUnit4, 1.0f);
    }
};

Constants g_10675280;
