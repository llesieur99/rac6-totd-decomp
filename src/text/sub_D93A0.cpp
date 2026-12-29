/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D93A0`
 * Address  : 0x000D93A0 (disc)
 * Extent   : 0x000D93A0 .. 0x000D9420 (128 bytes, 32 instructions)
 * Global   : `g_00844948`, at 0x00844948 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890780 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D93A0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Dispatch_D9370 {
    char pad[20];
    int state;
};

typedef void (Dispatch_D9370::*Handler_D9370)();
extern Handler_D9370 g_00844948[];

extern "C"
extern "C" void sub_D93A0(Dispatch_D9370 *object)
{
    Handler_D9370 handler = g_00844948[object->state];
    (object->*handler)();
}
