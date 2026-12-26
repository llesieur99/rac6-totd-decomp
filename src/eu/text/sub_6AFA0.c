/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_6AFA0
 * Address  : 0x0006AFA0 (disc)
 * Extent   : 0x0006AFA0 .. 0x0006AFC0 (32 bytes, 8 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Records, for an element of the set's array, the caller's word, the
 * element's index and the byte at 0x71 of the element. The element size
 * (0x200) is the shift of the index; the array starts at 0xC0.
 * -frename-registers: without it the three intermediate values all go to
 * r0 (3 words differ), with it they are r7, r6 and r0 as in the retail.
 */

struct Item {
    char pad_00[0x71];
    unsigned char f_71;
    char pad_72[0x200 - 0x72];
};

struct Set {
    char pad_00[0xC0];
    struct Item items[16];
    char pad_20c0[0x2118 - 0x20C0];
    int f_2118;
    unsigned int f_211c;
    int f_2120;
};

void sub_6AFA0(struct Item *item, struct Set *set, int p2)
{
    set->f_2118 = p2;
    set->f_211c = ((unsigned int)item - (unsigned int)set->items) / sizeof(struct Item);
    set->f_2120 = item->f_71;
}
