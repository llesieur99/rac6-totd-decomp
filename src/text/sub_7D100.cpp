/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Handles every record whose bit is set in the pending mask.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7D100`
 * Address  : 0x0007D100 (disc)
 * Extent   : 0x0007D100 .. 0x0007D188 (136 bytes, 34 instructions)
 * Callee   : `sub_12B40`, at 0x00012B40 (disc)
 * Global   : `g_10650B80`, at 0x10650B80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B198 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7D100.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Pending {
    char pad_0[0xe8];
    unsigned long long mask;
    void clear(int bit) { mask ^= 1ULL << bit; }
};
struct Record { char data[0x80]; };

extern "C" void sub_12B40(Record *);
extern Record *g_10650B80;
extern "C" void sub_7D100(Pending *);

extern "C" void sub_7D100(Pending *p0)
{
    while (p0->mask) {
        int bit = 63 - __builtin_clzll(p0->mask);
        p0->clear(bit);
        sub_12B40(&g_10650B80[bit]);
    }
}
