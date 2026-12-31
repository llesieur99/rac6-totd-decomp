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
 * Symbol   : `sub_23E090`
 * Address  : 0x0023E090
 * Extent   : 0x0023E090 .. 0x0023E338 (680 bytes, 170 instructions)
 * Symbol   : `sub_23E338`
 * Address  : 0x0023E338
 * Extent   : 0x0023E338 .. 0x0023E364 (44 bytes, 11 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_1E06C8`, at 0x001E06C8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor gives
 *            the functions
 * Slots    : 0x00897AF4, 0x00897AFC, 0x00897B00, 0x00897B24,
 *            0x00897B28, 0x00897B2C, 0x00897B30, 0x00897B34 (disc), the
 *            slots of the TOC entries the file reads
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 724 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_23E090`.  Updates an object's fractional and integer experience
 *   counters, advances its level against `g_101B9EE8`, posts a level-up
 *   notification via `sub_1E06C8`, updates two stat floats, and triggers
 *   an effect via `sub_137E0` and `sub_11070` when `g_10731D00->f_d0 > 1`.
 * * `sub_23E338`.  Adds the object's stored integer counter to the float
 *   argument and tail-calls `sub_23E090`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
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

struct sub_23E090_s0 {
    char pad_0[0x418];
    unsigned int f_418;
};

struct sub_23E090_obj {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x176C];
    float f_1784;
    float f_1788;
    char pad_178C[0x2DC];
    struct sub_23E090_s0 *f_1a68;
    char pad_1a6C[0xAC];
    float f_1b18;
    char pad_1b1C[0x45];
    unsigned char f_1b61;
    char pad_1b62[0x6];
    float f_1b68;
};

struct sub_23E090_table {
    unsigned int xp[100];
    float stat[100];
};

struct sub_23E090_globals {
    char pad_0[0xB4];
    float f_b4;
    char pad_b8[0x18];
    unsigned int f_d0;
};

struct sub_23E090_l1 {
    unsigned int f_0;
    char pad_4[0x60];
    unsigned int f_64;
    char pad_68[0x18];
};

extern "C" {
extern struct sub_23E090_table g_101B9EE8[];
extern struct sub_23E090_globals g_10731D00[];
extern void sub_11070(void *, void *);
extern void sub_137E0(void *, int);
extern int sub_1E06C8(int, const char *, float, int, int, int, int, int, int, int);
void sub_23E090(struct sub_23E090_obj *p0, int p1, float f0);
void sub_23E338(struct sub_23E090_obj *p0, int p1, float f0);
}

extern "C" void sub_23E090(struct sub_23E090_obj *p0, int p1, float f0)
{
    unsigned int n = (unsigned int)f0;
    float frac = f0 - (float)n;
    if (frac > 0.0f) {
        p0->f_1b68 += frac;
    }
    p0->f_1a68->f_418 = n;
    if (p0->f_1b68 > 1.0f) {
        p0->f_1b68 -= 1.0f;
        p0->f_1a68->f_418++;
    }

    unsigned char old_lvl = p0->f_1b61;
    while (p0->f_1b61 < 99 &&
           f0 >= (float)g_101B9EE8->xp[p0->f_1b61 + 1] &&
           (float)g_101B9EE8->xp[p0->f_1b61 + 1] > 0.0f) {
        p0->f_1b61++;
    }

    if (p0->f_1b61 == old_lvl) {
        return;
    }

    if (old_lvl == 0) {
        sub_1E06C8(7, "level up first", 1.0f, 0, 1, 0, 0, 0, 0, 0);
    } else if (p0->f_1b61 == 99 || (float)g_101B9EE8->xp[p0->f_1b61 + 1] <= 0.0f) {
        sub_1E06C8(5, "level up max", 1.0f, 0, 1, 0, 0, 0, 0, 0);
    } else {
        sub_1E06C8(6, "level up", 10.0f, 0, 1, 0, 0, 0, 0, 0);
    }

    float val = g_101B9EE8->stat[p0->f_1b61];
    p0->f_1784 = val;
    p0->f_1788 = val;

    if (g_10731D00->f_d0 > 1) {
        char l0[16];
        struct sub_23E090_l1 l1;
        sub_137E0(&l1, 0x8C);
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_11070(l0, &l1);
        p0->f_1b18 = g_10731D00->f_b4;
    }
}

extern "C" void sub_23E338(struct sub_23E090_obj *p0, int p1, float f0)
{
    sub_23E090(p0, p1, (float)p0->f_1a68->f_418 + f0);
}
