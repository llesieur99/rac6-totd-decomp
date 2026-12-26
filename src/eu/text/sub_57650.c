/*
 * Target   : EU (BCES00052)
 * Address  : 0x00057650 (disc)
 * Extent   : 0x00057650 .. 0x00057708 (184 bytes, 46 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A2C4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct sub_57650_item {
    char pad_0[0x40];
    char *f_40;
    char pad_44[0x20];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_57650_table {
    struct sub_57650_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern struct sub_57650_table g_1064FC80[];
extern char *sub_11CC0(unsigned long long, unsigned long long);

static inline struct sub_57650_item *sub_57650_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_57650_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (struct sub_57650_item *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

unsigned long long sub_57650(char *self, int kind)
{
    char *result = self + 0x250;

    if (kind != 111) {
        result = self + 0x470;
        if (kind != 227) {
            switch (kind) {
            case 108: {
                struct sub_57650_item *item =
                    sub_57650_find(*(unsigned int *)(self + 0x4AC));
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
