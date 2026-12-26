/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7D0D0`
 * Address  : 0x0007D0D0 (disc)
 * Extent   : 0x0007D0D0 .. 0x0007D158 (136 bytes, 34 instructions)
 * Callee   : `sub_12B40`, at 0x00012B40 (disc)
 * Global   : `g_10650B80`, at 0x10650B80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B198 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Handles every record whose bit is set in the pending mask.
 */

struct Pending {
    char pad_0[0xe8];
    unsigned long long mask;
    void clear(int bit) { mask ^= 1ULL << bit; }
};
struct Record { char data[0x80]; };

extern "C" void sub_12B40(Record *);
extern Record *g_10650B80;
extern "C" void sub_7D0D0(Pending *);

void sub_7D0D0(Pending *p0)
{
    while (p0->mask) {
        int bit = 63 - __builtin_clzll(p0->mask);
        p0->clear(bit);
        sub_12B40(&g_10650B80[bit]);
    }
}
