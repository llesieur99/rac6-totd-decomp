/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_177AA0`
 * Address  : 0x00177AA0 (disc)
 * Extent   : 0x00177AA0 .. 0x00177B20 (128 bytes, 32 instructions)
 * Global   : `g_00847760`, at 0x00847760 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893008 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_177AA0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Dispatch177A70 {
    char pad[20];
    int state;
};

typedef void (Dispatch177A70::*Handler)();
extern Handler g_00847760[];

extern "C"
extern "C" void sub_177AA0(Dispatch177A70 *object)
{
    Handler handler = g_00847760[object->state];
    (object->*handler)();
}
