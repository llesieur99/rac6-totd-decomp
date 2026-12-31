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
 * Symbol   : `sub_4DD50`
 * Address  : 0x0004DD50
 * Extent   : 0x0004DD50 .. 0x0004DDFC (172 bytes, 43 instructions)
 * Symbol   : `sub_50BE0`
 * Address  : 0x00050BE0
 * Extent   : 0x00050BE0 .. 0x00051230 (1616 bytes, 404 instructions)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_10F50`, at 0x00010F50 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_11A10`, at 0x00011A10 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Callee   : `sub_131F0`, at 0x000131F0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor gives
 *            the functions
 * Slots    : 0x0088A144, 0x0088A160, 0x0088A174, 0x0088A188,
 *            0x0088A18C, 0x0088A244, 0x0088A248 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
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
 * of the European disc, 1788 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_4DD50`.  Looks an entry up by handle, optionally calls `sub_10630`,
 *   and calls `sub_11A10`.
 * * `sub_50BE0`.  Transitions state byte at 0x764 between states 1, 2, and 3,
 *   updating flags, animations, effects, and calling `sub_4DD50`.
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
 * * The extent.  The last 4 bytes of `sub_50BE0` are a `nop` the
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

struct sub_50BE0_clip {
    char pad_0[0x20];
};

struct sub_50BE0_model {
    char pad_0[0x40];
    struct sub_50BE0_clip *clips;
};

struct sub_50BE0_item {
    char pad_0[0x40];
    unsigned int f_40;
    char pad_44[0x10];
    struct sub_50BE0_model *f_54;
    char pad_58[0xC];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_50BE0_table {
    struct sub_50BE0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_50BE0_obj {
    char pad_0[0x14];
    struct sub_50BE0_item *f_14;
    char pad_18[0x72C];
    unsigned int f_744;
    unsigned int f_748;
    unsigned int f_74c;
    float f_750;
    float f_754;
    unsigned int pad_758;
    unsigned int f_75c;
    unsigned int pad_760;
    unsigned char f_764;
};

extern "C" {
extern struct sub_50BE0_table g_1064FC80[];
extern void sub_10630(void *, int);
extern void sub_10F50(unsigned int);
extern void sub_11230(void *, void *, float, float, float);
extern void sub_116A0(unsigned int, int);
extern void sub_11A10(unsigned int, unsigned int);
extern float sub_12C40(void *, unsigned int);
extern void sub_131F0(unsigned int, float, float, float, float, float, float, int);
}

static inline struct sub_50BE0_item *sub_50BE0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_50BE0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (struct sub_50BE0_item *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_4DD50(struct sub_50BE0_obj *p0, unsigned int p1, int p2, int p3)
{
    struct sub_50BE0_item *v0 = sub_50BE0_find(p1);
    if (p3 != 0) {
        sub_10630(v0, 0);
    }
    sub_11A10(v0->f_40, (unsigned int)(p2 + 1));
}

extern "C" void sub_50BE0(struct sub_50BE0_obj *p0, int p1)
{
    struct sub_50BE0_item *v0 = sub_50BE0_find(p0->f_744);
    unsigned char old = p0->f_764;

    switch (old) {
    case 1:
        p0->f_75c |= 0x40;
        if (old != p1) {
            sub_116A0((unsigned int)sub_50BE0_find(p0->f_748), 0);
            sub_116A0((unsigned int)sub_50BE0_find(p0->f_74c), 0);
        }
        break;
    case 2:
        p0->f_75c &= ~0x40;
        if (old != p1) {
            sub_116A0((unsigned int)sub_50BE0_find(p0->f_748), 0);
            sub_116A0((unsigned int)sub_50BE0_find(p0->f_74c), 0);
            sub_10F50(p0->f_14->f_64);
            sub_10F50(p0->f_744);
        }
        break;
    case 3:
        p0->f_75c |= 0x200;
        break;
    }

    int changed = (p0->f_764 != p1);
    p0->f_764 = (unsigned char)p1;
    p0->f_754 = 0.0f;

    switch (p0->f_764) {
    case 1: {
        int a = 4;
        int b = 5;
        if (p0->f_75c & 0x200) {
            a = 6;
            b = 6;
        }
        sub_11230(p0->f_14, &p0->f_14->f_54->clips[a], 0.0f, 1.0f, 0.2f);
        sub_11230(v0, &v0->f_54->clips[b], 0.0f, 1.0f, 0.2f);
        p0->f_750 = sub_12C40(p0->f_14, a);
        sub_131F0(p0->f_14->f_64, 1.0f, 0.00125f, 0.4f, 1.0f, 1.0f, 0.75f, 0);
        sub_131F0(p0->f_744, 1.0f, 0.00125f, 0.4f, 1.0f, 1.0f, 0.75f, 0);
        if (changed) {
            sub_4DD50(p0, p0->f_748, a, 1);
            sub_4DD50(p0, p0->f_74c, b, 1);
        }
        break;
    }
    case 2: {
        int a = 4;
        int b = 5;
        if (p0->f_75c & 0x200) {
            a = 6;
            b = 6;
        }
        sub_11230(p0->f_14, &p0->f_14->f_54->clips[a], 0.0f, 1.0f, 0.2f);
        sub_11230(v0, &v0->f_54->clips[b], 0.0f, 1.0f, 0.2f);
        p0->f_750 = sub_12C40(p0->f_14, a);
        if (changed) {
            sub_4DD50(p0, p0->f_748, a, 1);
            sub_4DD50(p0, p0->f_74c, b, 1);
        }
        break;
    }
    case 3:
        sub_11230(p0->f_14, &p0->f_14->f_54->clips[30], 0.0f, 1.0f, 0.2f);
        sub_11230(v0, &v0->f_54->clips[29], 0.0f, 1.0f, 0.2f);
        p0->f_750 = sub_12C40(p0->f_14, 30);
        break;
    }
}
