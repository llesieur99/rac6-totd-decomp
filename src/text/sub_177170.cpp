/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_177170`
 * Address  : 0x00177170 (disc)
 * Extent   : 0x00177170 .. 0x001771F4 (132 bytes, 33 instructions)
 * Global   : `g_008476F0`, at 0x008476F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892FE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_177170.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Dispatch177140 {
    char pad[160];
    int state;
};

typedef void (Dispatch177140::*Handler)(int);
extern Handler g_008476F0[];

extern "C"
extern "C" void sub_177170(Dispatch177140 *object)
{
    Handler handler = g_008476F0[object->state];
    (object->*handler)(1);
}
