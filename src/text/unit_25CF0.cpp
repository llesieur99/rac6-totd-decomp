/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_25CF0`: a routine of two calls and two branches.
 * * `sub_25DB8`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_25CF0`
 * Address  : 0x00025CF0 (disc)
 * Extent   : 0x00025CF0 .. 0x00025DB8 (200 bytes, 50 instructions)
 * Symbol   : `sub_25DB8`
 * Address  : 0x00025DB8 (disc)
 * Extent   : 0x00025DB8 .. 0x00025DEC (52 bytes, 13 instructions)
 * Callee   : `sub_119B0`, at 0x000119B0 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_25CF0.cpp
 *
 * The source of `sub_25CF0` and `sub_25DB8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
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

struct State { char pad[1060]; int value; };

extern "C" int sub_25DB8(void)
{
    return sub_25CF0(19) - (*(State *)&g_101EFB20).value;
}
