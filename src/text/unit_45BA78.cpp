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
 * Symbol   : `sub_45BA78`
 * Address  : 0x0045BA78
 * Extent   : 0x0045BA78 .. 0x0045BB78 (256 bytes, 64 instructions)
 * Symbol   : `sub_45BB78`
 * Address  : 0x0045BB78
 * Extent   : 0x0045BB78 .. 0x0045BC28 (176 bytes, 44 instructions)
 * Callee   : `sub_2509D8`, at 0x002509D8 (disc)
 * Callee   : `sub_251F58`, at 0x00251F58 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_2D0058`, at 0x002D0058 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A5CF4, 0x008A5D00 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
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
 * of the European disc, 432 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_45BA78`. Calls sub_251F58 for each live node in the selected list.
 * * `sub_45BB78`. Sends request 0x31, processes the list and calls slot 0x18.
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

struct vtbl_45B820 {
    char pad_0[0x18];
    void (*f_18)(struct obj_45B820 *);
};

struct obj_45B820 {
    struct vtbl_45B820 *vtable;
    char pad_4[0x10];
    unsigned int f_14;
    char pad_18[0x208 - 0x18];
    unsigned int f_208;
};

struct entry_45B820 {
    char pad_0[0x4];
    unsigned short f_4;
    char pad_6[0xA - 0x6];
};

struct table1_45B820 {
    struct entry_45B820 *entries;
};

struct slot_45B820 {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x180 - 0x68];
};

struct table2_45B820 {
    struct slot_45B820 *slots;
    char pad_4[0x10 - 0x4];
    unsigned int max_idx;
};

struct req_45B820 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

extern "C" {
extern struct table1_45B820 g_10724B24;
extern struct table2_45B820 g_1064FC80;
extern unsigned int sub_2509D8(unsigned short, unsigned int **);
extern void sub_251F58(struct slot_45B820 *);
extern void sub_252E28(struct req_45B820 *, int);
extern void sub_24F0E8(char *, struct req_45B820 *);
extern void sub_2D0058(unsigned int, int);

void sub_45BA78(struct obj_45B820 *p0);
void sub_45BB78(struct obj_45B820 *p0);
}

static inline struct slot_45B820 *lookup_45B820(unsigned int h)
{
    unsigned int si = h & 0xFFFFU;
    if (si > g_1064FC80.max_idx)
        return 0;
    struct slot_45B820 *s = &g_1064FC80.slots[si];
    int mask = (int)((s->f_64 - h) | (h - s->f_64)) >> 31;
    return (struct slot_45B820 *)((unsigned int)s & ~mask);
}

extern "C" void sub_45BA78(struct obj_45B820 *p0)
{
    unsigned int idx = p0->f_208;
    if (idx == ~0u)
        return;

    unsigned int *list;
    struct entry_45B820 *e = &g_10724B24.entries[idx];
    sub_2509D8((unsigned short)idx, &list);

    for (unsigned int i = 0; i < e->f_4; i++) {
        struct slot_45B820 *s = lookup_45B820(list[i]);
        if (s != 0)
            sub_251F58(s);
    }
}

extern "C" void sub_45BB78(struct obj_45B820 *p0)
{
    char l0[16];
    struct req_45B820 l1;
    sub_252E28(&l1, 0x31);
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(l0, &l1);
    sub_2D0058(p0->f_14, -1);
    sub_45BA78(p0);
    p0->vtable->f_18(p0);
}
