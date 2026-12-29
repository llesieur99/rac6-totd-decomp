/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_156FC0`
 * Address  : 0x00156FC0 (disc)
 * Extent   : 0x00156FC0 .. 0x00157040 (128 bytes, 32 instructions)
 * Global   : `g_00846FC0`, at 0x00846FC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892888 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_156FC0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct StateDispatch {
    char pad[20];
    int state;
};

typedef void (StateDispatch::*Handler)();
extern Handler g_00846FC0[];

extern "C"
extern "C" void sub_156FC0(StateDispatch *object)
{
    Handler handler = g_00846FC0[object->state];
    (object->*handler)();
}
