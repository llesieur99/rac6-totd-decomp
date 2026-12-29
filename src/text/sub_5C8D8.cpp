/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes the assembler alignment nop at 0x0005C9C4.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5C8D8`
 * Address  : 0x0005C8D8 (disc)
 * Extent   : 0x0005C8D8 .. 0x0005C998 (192 bytes, 48 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5C8D8.cpp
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

struct Entry { unsigned id; float limit; };
struct S { char pad[36]; struct Entry *entries; char gap[120]; unsigned count; };
extern unsigned g_106755B0;

extern "C" unsigned sub_5C8D8(struct S *s)
{
    unsigned r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    float x = (r >> 8) * 0x1p-24f;
    unsigned i;
    for (i=0;i<s->count;i++) {
        struct Entry *entry = &s->entries[i];
        if (x <= entry->limit) return entry->id;
    }
    return 7;
}
