/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Records the chosen entry of the object: its value, its index and its
 * byte at 0x71.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7A378`
 * Address  : 0x0007A378 (disc)
 * Extent   : 0x0007A378 .. 0x0007A398 (32 bytes, 8 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7A378.cpp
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

struct Entry {
    char pad_00[0x71];
    unsigned char f_71;
    char pad_72[0x200 - 0x72];
};

struct Owner {
    char pad_0000[0xc0];
    struct Entry entries[1];
    char pad_02c0[0x2118 - 0x2c0];
    int f_2118;
    int f_211c;
    int f_2120;
};

extern "C" void sub_7A378(struct Entry *entry, struct Owner *owner, int value)
{
    owner->f_2118 = value;
    owner->f_211c = (unsigned)((char *)entry - (char *)owner->entries) / sizeof(struct Entry);
    owner->f_2120 = entry->f_71;
}
