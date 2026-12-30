/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2DAC48`
 * Address  : 0x002DAC48
 * Extent   : 0x002DAC48 .. 0x002DADD8 (400 bytes, 100 instructions)
 * Symbol   : `sub_2DADD8`
 * Address  : 0x002DADD8
 * Extent   : 0x002DADD8 .. 0x002DAE0C (52 bytes, 13 instructions)
 * Symbol   : `sub_2DAE10`
 * Address  : 0x002DAE10
 * Extent   : 0x002DAE10 .. 0x002DAE44 (52 bytes, 13 instructions)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x0089F398, 0x0089F39C (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Callee   : `sub_24F8A8`, at 0x0024F8A8 (disc)
 * Callee   : `sub_2DB218`, at 0x002DB218 (disc)
 * Callee   : `sub_251EB8`, at 0x00251EB8 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
 *            -ffunction-sections -frename-registers
 *            -fno-strict-aliasing
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 504 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2DAC48` resets an object and fills its list of indices in a shuffled order.
 * * `sub_2DADD8` and `sub_2DAE10` run another routine on it first.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_2DAC48` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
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

struct sub_2DAC48_s0 {
    unsigned char pad_0[0x68];
    int count_68;
};
struct sub_2DAC48_s1 {
    unsigned char pad_0[0x54];
    sub_2DAC48_s0 *f_54;
    unsigned char pad_58[0x118 - 0x58];
    unsigned long long mask_118;
    inline void enable(int count)
    {
        mask_118 = (((1ULL << count) - 1) << 1) | mask_118;
    }
};
struct sub_2DAC48_s5 {
    unsigned char pad_0[0xb4];
    float f_b4;
};
struct sub_2DAC48_s2 {
    int f_0;
    float f_4;
    unsigned char f_8;
    inline void reset();
};
struct sub_2DAC48_s3 {
    int ids_0[100];
    int count_190;
    int next_194;
    unsigned char f_198;
    inline void fill(int count);
};
struct sub_2DAC48_s4 {
    unsigned char pad_0[0x14];
    sub_2DAC48_s1 *f_14;
    unsigned char pad_18[0x20 - 0x18];
    sub_2DAC48_s2 state_20;
    unsigned char f_2c;
    unsigned char pad_2d[0x38 - 0x2d];
    sub_2DAC48_s3 bag_38;
};
extern "C" {
extern sub_2DAC48_s5 g_10731D00;
extern unsigned int g_106755B0;
extern void sub_24F8A8(sub_2DAC48_s1 *, int);
extern void sub_2DB218(int *, int *);
extern void sub_251EB8(sub_2DAC48_s4 *);
extern void sub_2513F8(sub_2DAC48_s4 *);
}

static inline unsigned int random_next(void)
{
    g_106755B0 = (g_106755B0 * 214013 + 2531011) >> 1;
    return g_106755B0;
}

inline void sub_2DAC48_s2::reset()
{
    f_0 = 0;
    f_8 = 1;
    f_4 = g_10731D00.f_b4;
}

inline void sub_2DAC48_s3::fill(int count)
{
    for (int i = 0; i < count; i++)
        ids_0[i] = i;
    for (int i = count - 1; i > 1; i--)
        sub_2DB218(&ids_0[i], &ids_0[random_next() % (count - i)]);
    count_190 = count;
    next_194 = 0;
    f_198 = 0;
}

extern "C" void sub_2DAC48(sub_2DAC48_s4 *self)
{
    self->f_2c = 0;
    self->state_20.reset();
    sub_24F8A8(self->f_14, 0);
    self->f_14->enable(self->f_14->f_54->count_68);
    self->bag_38.fill(self->f_14->f_54->count_68);
}

extern "C" void sub_2DADD8(sub_2DAC48_s4 *p0)
{
    sub_251EB8(p0);
    sub_2DAC48(p0);
}

extern "C" void sub_2DAE10(sub_2DAC48_s4 *p0)
{
    sub_2513F8(p0);
    sub_2DAC48(p0);
}
