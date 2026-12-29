/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_3A3D8`
 * Address  : 0x0003A3D8 (disc)
 * Extent   : 0x0003A3D8 .. 0x0003A4B8 (224 bytes, 56 instructions)
 * Callee   : `sub_11390`, at 0x00011390 (disc)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_3A3D8.cpp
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

struct Item { char pad[100]; unsigned value; };
extern "C" void *sub_827F38(void *, int, unsigned);
extern "C" unsigned sub_11390(int, struct Item **, int, int);

extern "C" unsigned sub_3A3D8(void)
{
    struct Item *items[4];
    unsigned i, count;
    sub_827F38(items, 0, sizeof items);
    count = sub_11390(4099, items, 4, 0);
    for (i = 0; i < count; ++i)
        if (items[i])
            return items[i]->value;
    return 0;
}
