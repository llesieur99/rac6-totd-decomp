/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Records, for an element of the set's array, the caller's word, the
 * element's index and the byte at 0x71 of the element. The element size
 * (0x200) is the shift of the index; the array starts at 0xC0.
 * -frename-registers: without it the three intermediate values all go to
 * r0 (3 words differ), with it they are r7, r6 and r0 as in the retail.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6AFD0`
 * Address  : 0x0006AFD0 (disc)
 * Extent   : 0x0006AFD0 .. 0x0006AFF0 (32 bytes, 8 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6AFD0.cpp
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

extern "C" void sub_6AFD0(struct Item *item, struct Set *set, int p2)
{
    set->f_2118 = p2;
    set->f_211c = ((unsigned int)item - (unsigned int)set->items) / sizeof(struct Item);
    set->f_2120 = item->f_71;
}
