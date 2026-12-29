/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_67DC8`
 * Address  : 0x00067DC8 (disc)
 * Extent   : 0x00067DC8 .. 0x00067EA8 (224 bytes, 56 instructions)
 * Callee   : `sub_13E00`, at 0x00013E00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A990, 0x0088A994 (disc)
 * Global   : `g_10723AE4`, at 0x10723AE4 (disc)
 * Global   : `g_10723AE8`, at 0x10723AE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_67DC8.cpp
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
    char pad[64];
    void *object;
    char gap[16];
    void *value;
    char rest[56];
};
extern unsigned g_10723AE4;
extern struct Entry *g_10723AE8;
extern "C" unsigned char sub_13E00(void *,int);

extern "C" void *sub_67DC8(void)
{
    unsigned i;
    for (i=0; i<g_10723AE4; ++i) {
        struct Entry *entry = &g_10723AE8[i];
        if (entry->object && sub_13E00(entry->object,547))
            return entry->value;
    }
    return 0;
}
