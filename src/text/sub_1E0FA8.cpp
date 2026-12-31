/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E0FA8`
 * Address  : 0x001E0FA8 (disc)
 * Extent   : 0x001E0FA8 .. 0x001E1044 (156 bytes, 39 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008954A8 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct sub_1E0FA8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1E0FA8_table {
    struct sub_1E0FA8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1E0FA8_s0 {
    unsigned long long f_0;
};

struct sub_1E0FA8_s1 {
    unsigned long long f_0;
};

struct sub_1E0FA8_s2 {
    char pad_0[0x8];
    unsigned long long f_8;
    char pad_10[0x10];
    unsigned long long f_20[1];
    char pad_28[0x2C];
    int f_54;
};

extern struct sub_1E0FA8_s0 g_10027BE0[];
extern struct sub_1E0FA8_s1 g_10027BC0[];
extern struct sub_1E0FA8_table g_1064FC80[];

static inline char *sub_1E0FA8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1E0FA8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

int sub_1E0FA8(struct sub_1E0FA8_s2 *p0, int p1)
{
    if (p0->f_54 != p1) {
        unsigned long long v = p0->f_20[p1];
        if (sub_1E0FA8_find((v & g_10027BE0->f_0) >> g_10027BC0->f_0) != 0) {
            p0->f_8 = v;
            p0->f_54 = p1;
            return 1;
        }
    }
    return 0;
}
}
