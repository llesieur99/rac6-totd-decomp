/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C8128`
 * Address  : 0x000C8128
 * Extent   : 0x000C8128 .. 0x000C81A8 (128 bytes, 32 instructions)
 * Global   : `g_00844130`, at 0x00844130 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890330 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C8128.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct StateDispatch {
    char pad[16];
    int state;
};

typedef void (StateDispatch::*Handler)();
extern Handler g_00844130[];

extern "C"
extern "C" void sub_C8128(StateDispatch *object)
{
    Handler handler = g_00844130[object->state];
    (object->*handler)();
}
