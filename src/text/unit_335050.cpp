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
 * Symbol   : `sub_335050`
 * Address  : 0x00335050
 * Extent   : 0x00335050 .. 0x00335108 (184 bytes, 46 instructions)
 * Symbol   : `sub_335208`
 * Address  : 0x00335208
 * Extent   : 0x00335208 .. 0x00335278 (112 bytes, 28 instructions)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_252418`, at 0x00252418 (disc)
 * Callee   : `sub_252F58`, at 0x00252F58 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A0F54 (disc)
 * Global   : `g_101EFA60`, at 0x101EFA60 (disc)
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
 * of the European disc, 296 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_335050`. For each entry from index 0x5c to index 0x60 of the
 *   0x60-byte array at 0x70 whose word at 0x4 is not 0, calls `sub_253048`
 *   on the entry's part at 0x50.
 * * `sub_335208`. Calls `sub_252418`, the routine, `sub_253048` and
 *   `sub_252F58`.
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
 * * The extent.  The last 4 bytes of `sub_335050` are a `nop` the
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

struct sub_335050_item {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x48];
    char f_50[0x10];
};

struct sub_335050_obj {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x44];
    int f_5c;
    int f_60;
    char pad_64[0xc];
    struct sub_335050_item f_70[1];
};

extern "C" {
extern char g_101EFA60[];
void sub_252418(unsigned long long, unsigned int);
void sub_252F58(void *);
void sub_253048(void *, int);
void sub_335050(struct sub_335050_obj *p0);
void sub_335208(struct sub_335050_obj *p0);
}

extern "C" void sub_335050(struct sub_335050_obj *p0)
{
    if (p0->f_5c >= 0 && p0->f_60 >= 0) {
        for (int i = p0->f_5c; i <= p0->f_60; i++) {
            struct sub_335050_item *item = &p0->f_70[i];
            if (item->f_4 != 0)
                sub_253048(item->f_50, 0);
        }
    }
}

extern "C" void sub_335208(struct sub_335050_obj *p0)
{
    sub_252418((unsigned long long)(unsigned int)g_101EFA60 + 8, p0->f_14);
    sub_335050(p0);
    sub_253048((char *)p0 + 0x1360, 0);
    sub_252F58(p0);
}
