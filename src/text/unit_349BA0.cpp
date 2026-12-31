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
 * Symbol   : `sub_349BA0`
 * Address  : 0x00349BA0
 * Extent   : 0x00349BA0 .. 0x00349DE8 (584 bytes, 146 instructions)
 * Symbol   : `sub_34AB80`
 * Address  : 0x0034AB80
 * Extent   : 0x0034AB80 .. 0x0034AC08 (136 bytes, 34 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_493030`, at 0x00493030 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A1438, 0x008A143C, 0x008A1440, 0x008A1468,
 *            0x008A1478, 0x008A147C, 0x008A1480, 0x008A1484,
 *            0x008A1488, 0x008A148C (disc)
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
 * of the European disc, 720 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_349BA0`.  Stores the new state at 0x3B8, clears 0x3BC, and
 *   dispatches on state 0..7 to start animations, optionally trigger
 *   `sub_252E28`/`sub_24F0E8` (states 0..3) or randomize a timer
 *   (state 4), and store the duration at 0x3A8.
 * * `sub_34AB80`.  Calls `sub_252E28` and `sub_24F0E8` with parameter
 *   0x50, transitions via `sub_349BA0(p0, 2)`, and resets fields 0x30,
 *   0x34 (4.0f), and 0x38.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 2 functions differ).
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

struct sub_349BA0_anim {
    char pad_0[0x40];
    unsigned int f_40;
};

struct sub_349BA0_sub {
    char pad_0[0x54];
    struct sub_349BA0_anim *f_54;
};

struct sub_349BA0_obj {
    char pad_0[0x14];
    struct sub_349BA0_sub *f_14;
    char pad_18[0x18];
    unsigned int f_30;
    float f_34;
    unsigned int f_38;
    char pad_3c[0x364];
    float f_3a0;
    float f_3a4;
    float f_3a8;
    char pad_3ac[0xc];
    int f_3b8;
    int f_3bc;
};

struct sub_34AB80_l1 {
    struct sub_349BA0_sub *f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

extern "C" {
extern unsigned int g_106755B0;
void sub_24F0E8(char *, struct sub_34AB80_l1 *);
void sub_252E28(struct sub_34AB80_l1 *, int);
float sub_493030(struct sub_349BA0_sub *, int);
void sub_494348(struct sub_349BA0_sub *, unsigned int, float, float, float);
void sub_349BA0(struct sub_349BA0_obj *p0, int state);
void sub_34AB80(struct sub_349BA0_obj *p0);
}

static inline float rand_01()
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return (float)((r >> 8) & 0xFFFFFFu) * 5.9604645e-08f;
}

extern "C" void sub_349BA0(struct sub_349BA0_obj *p0, int state)
{
    p0->f_3b8 = state;
    p0->f_3bc = 0;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3: {
        char l0[16];
        struct sub_34AB80_l1 l1;
        sub_252E28(&l1, 0x51);
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(l0, &l1);
        sub_494348(p0->f_14, p0->f_14->f_54->f_40, 0.0f, 1.0f, 0.1f);
        p0->f_3a8 = sub_493030(p0->f_14, 0);
        break;
    }
    case 4: {
        p0->f_3a4 = 5.0f;
        p0->f_3a0 = 3.0f + rand_01() * 5.0f;
        sub_494348(p0->f_14, p0->f_14->f_54->f_40 + 0x20, 0.0f, 1.0f, 0.1f);
        p0->f_3a8 = sub_493030(p0->f_14, 1);
        break;
    }
    case 7: {
        sub_494348(p0->f_14, p0->f_14->f_54->f_40 + 0x80, 0.0f, 1.0f, 0.1f);
        p0->f_3a8 = 0.35f;
        break;
    }
    case 6:
        break;
    case 5: {
        sub_494348(p0->f_14, p0->f_14->f_54->f_40 + 0xA0, 0.0f, 1.0f, 0.1f);
        p0->f_3a8 = sub_493030(p0->f_14, 5);
        break;
    }
    }
}

extern "C" void sub_34AB80(struct sub_349BA0_obj *p0)
{
    char l0[16];
    struct sub_34AB80_l1 l1;
    sub_252E28(&l1, 0x50);
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(l0, &l1);
    sub_349BA0(p0, 2);
    p0->f_30 = 0;
    p0->f_34 = 4.0f;
    p0->f_38 = 0;
}
