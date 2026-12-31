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
 * Symbol   : `sub_361408`
 * Address  : 0x00361408
 * Extent   : 0x00361408 .. 0x00361748 (832 bytes, 208 instructions)
 * Symbol   : `sub_361910`
 * Address  : 0x00361910
 * Extent   : 0x00361910 .. 0x00361938 (40 bytes, 10 instructions)
 * Callee   : `sub_252B28`, at 0x00252B28 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A1A28 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 872 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * sub_361408 draws a length and two angles, then randomises each component's sign.
 * sub_361910 clears two fields and sets three parameters before drawing the vector.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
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

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct State {
    Vec value;
    char pad_10[16];
    unsigned int f_20;
    float f_24, low, high, f_30;
};

extern "C" unsigned int g_106755B0;
extern "C" void sub_252B28(float *, float *, float);

static inline unsigned int nextRandom()
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}

static inline float randomUnit()
{
    return (nextRandom() >> 7) * 5.9604644775390625e-8f;
}

static inline Vec makeVec(float x, float y, float z)
{
    Vec result = { x, y, z, 0.0f };
    return result;
}

extern "C" void sub_361408(State *p)
{
    const float pi = 3.14159265358979323846f;
    float low = p->low, high = p->high;
    float length = randomUnit() * (high - low) + low;
    int angle = (int)(nextRandom() & 4095) - 2048;
    float elevation = randomUnit() * pi - pi * 0.5f;
    float s, c, se, ce;
    sub_252B28(&s, &c, (float)angle * pi * (1.0f / 2048.0f));
    sub_252B28(&se, &ce, elevation);
    p->value = makeVec(length * (ce * s), length * se, length * (ce * c));
    p->value.x *= (nextRandom() & 1) ? -1.0f : 1.0f;
    p->value.y *= (nextRandom() & 1) ? -1.0f : 1.0f;
    p->value.z *= (nextRandom() & 1) ? -1.0f : 1.0f;
}

extern "C" void sub_361910(State *p, float low, float high, float f)
{
    p->f_20 = 0;
    p->f_24 = 0.0f;
    p->f_30 = f;
    p->low = low;
    p->high = high;
    sub_361408(p);
}
