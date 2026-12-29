/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_25CF0`
 * Address  : 0x00025CF0 (disc)
 * Extent   : 0x00025CF0 .. 0x00025DB8 (200 bytes, 50 instructions)
 * Callee   : `sub_119B0`, at 0x000119B0 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_25CF0.cpp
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

/* Extent includes the verified trailing four-byte alignment nop. */
struct Record { char data[1032]; };
extern struct Table { char pad[1160]; struct Record records[19]; } g_101EFB20;
extern "C" int sub_119B0(char *);

extern "C" int sub_25CF0(int id)
{
    if (id == 19) {
        unsigned i;
        unsigned total = 0;
        for (i = 0; i < 19; ++i)
            total += sub_119B0(g_101EFB20.records[i].data);
        return total;
    }
    return sub_119B0(g_101EFB20.records[id].data);
}
