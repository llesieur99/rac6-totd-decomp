/*
 * Target   : EU (BCES00052)
 * Address  : 0x001867E8 (disc)
 * Extent   : 0x001867E8 .. 0x00186868 (128 bytes, 32 instructions)
 * Callee   : `sub_13510`, at 0x00013510 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893684 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor { char pad[20]; char *entry; char gap[2016]; int index; };
struct Element { char data[16]; };
extern struct Element *g_10723AD4;
extern unsigned char sub_13510(void *, struct Element *, int *);
int sub_1867E8(struct Actor *a)
{
    int result;
    _Bool inside = a->index != -1 && sub_13510(a->entry + 48, &g_10723AD4[a->index], &result);
    if (inside)
        return result;
    return -1;
}
