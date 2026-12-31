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
 * Symbol   : `sub_45B908`
 * Address  : 0x0045B908
 * Extent   : 0x0045B908 .. 0x0045BA78 (368 bytes, 92 instructions)
 * Callee   : `sub_2507B8`, at 0x002507B8 (disc)
 * Callee   : `sub_2517C8`, at 0x002517C8 (disc)
 * Callee   : `sub_250828`, at 0x00250828 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A5CE8, 0x008A5CFC (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 368 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_45B908`. Calls on the member at 0x100 and, on its tests, sets the state at 0x1F0.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 1 function differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The form.  The two pointers and the chained `if`s give the retail
 *   bytes; they are not shown to be the original form.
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

struct info_45B908 {
    char pad_0[0x20];
    unsigned long long f_20;
    char pad_28[0x40 - 0x28];
    unsigned int f_40;
};

struct timer_45B908 {
    int f_0;
    float f_4;
    unsigned char f_8;
};

struct anim_45B908 {
    char pad_0[0x4];
    float f_4;
};

struct obj_45B908 {
    char pad_0[0x8];
    char f_8[0xC];
    unsigned int f_14;
    char pad_18[0x100 - 0x18];
    struct anim_45B908 f_100;
    char pad_108[0x1F0 - 0x108];
    struct timer_45B908 f_1f0;
    char pad_1fc[0x228 - 0x1FC];
    unsigned long long f_228;
};

struct cfg_45B908 {
    char pad_0[0xB4];
    float f_b4;
};

extern "C" {
extern struct cfg_45B908 g_10731D00[];
extern char *sub_2507B8(void *, int);
extern unsigned char sub_2517C8(void *, void *);
extern void sub_250828(void *, unsigned int);

void sub_45B908(struct obj_45B908 *p0);
}

extern "C" void sub_45B908(struct obj_45B908 *p0)
{
    char *r = sub_2507B8(p0->f_8, 0x69);
    struct info_45B908 *info = (struct info_45B908 *)r;
    unsigned char hit = 0;
    if (p0->f_100.f_4 > 0.0f)
        hit = sub_2517C8(&p0->f_100, r);
    sub_250828(&p0->f_100, p0->f_14);
    unsigned int n = r ? info->f_40 : ~0u;
    if ((hit && n > 1) || p0->f_100.f_4 < 0.0f) {
        struct timer_45B908 *t = &p0->f_1f0;
        if (t->f_0 != 1) {
            if (t->f_0 != 2) {
                t->f_0 = (n == 2 && p0->f_100.f_4 > 0.0f) ? 1 : 2;
                t->f_8 = 1;
                t->f_4 = g_10731D00->f_b4;
            }
        }
        if (r)
            p0->f_228 = info->f_20;
    }
}
