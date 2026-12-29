/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_186818`
 * Address  : 0x00186818 (disc)
 * Extent   : 0x00186818 .. 0x00186898 (128 bytes, 32 instructions)
 * Callee   : `sub_13510`, at 0x00013510 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893684 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_186818.cpp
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

struct Actor { char pad[20]; char *entry; char gap[2016]; int index; };
struct Element { char data[16]; };
extern struct Element *g_10723AD4;
extern "C" unsigned char sub_13510(void *, struct Element *, int *);
extern "C" int sub_186818(struct Actor *a)
{
    int result;
    bool inside = a->index != -1 && sub_13510(a->entry + 48, &g_10723AD4[a->index], &result);
    if (inside)
        return result;
    return -1;
}
