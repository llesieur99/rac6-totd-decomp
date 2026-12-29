/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_252A0`
 * Address  : 0x000252A0 (disc)
 * Extent   : 0x000252A0 .. 0x00025378 (216 bytes, 54 instructions)
 * Callee   : `sub_1E08A0`, at 0x001E08A0 (disc)
 * Callee   : `sub_11650`, at 0x00011650 (disc)
 * Callee   : `sub_13240`, at 0x00013240 (disc)
 * Callee   : `sub_10740`, at 0x00010740 (disc)
 * Global   : `g_101AEFF8`, at 0x101AEFF8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888628 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_252A0.cpp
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

/* With strict aliasing the restore of r28 precedes the result store at +184. */
struct Entry { char pad[4]; unsigned short value; };
extern struct State { char pad[16]; unsigned slot; } g_101AEFF8;
extern "C" struct Entry *sub_1E08A0(unsigned);
extern "C" unsigned sub_11650(int);
extern "C" void sub_13240(unsigned);
extern "C" unsigned sub_10740(unsigned, int, int, int, int, int, int, int, int, int);

extern "C" void sub_252A0(int id)
{
    struct Entry *entry = sub_1E08A0(id);
    if (entry && entry->value) {
        unsigned owner = sub_11650(2);
        int value = entry->value;
        sub_13240(g_101AEFF8.slot);
        g_101AEFF8.slot = sub_10740(owner, value, 0, 0, 0, 0, 0, 0, 0, 255);
    }
}
