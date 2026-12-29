/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_57680`
 * Address  : 0x00057680 (disc)
 * Extent   : 0x00057680 .. 0x00057738 (184 bytes, 46 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A2C4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_57680.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_57680_item {
    char pad_0[0x40];
    char *f_40;
    char pad_44[0x20];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_57680_table {
    struct sub_57680_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern struct sub_57680_table g_1064FC80[];
extern "C" char *sub_11CC0(unsigned long long, unsigned long long);

static inline struct sub_57680_item *sub_57680_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_57680_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (struct sub_57680_item *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" unsigned long long sub_57680(char *self, int kind)
{
    char *result = self + 0x250;

    if (kind != 111) {
        result = self + 0x470;
        if (kind != 227) {
            switch (kind) {
            case 108: {
                struct sub_57680_item *item =
                    sub_57680_find(*(unsigned int *)(self + 0x4AC));
                if (item != 0)
                    result = item->f_40 + 0x20;
                break;
            }
            default:
                result = sub_11CC0((unsigned int)self, (unsigned int)kind);
                break;
            }
        }
    }
    return (unsigned int)result;
}
