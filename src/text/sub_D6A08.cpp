/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D6A08`
 * Address  : 0x000D6A08 (disc)
 * Extent   : 0x000D6A08 .. 0x000D6A88 (128 bytes, 32 instructions)
 * Global   : `g_00844810`, at 0x00844810 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008906E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D6A08.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Dispatch_D69D8 {
    char pad[96];
    int state;
};

typedef void (Dispatch_D69D8::*Handler_D69D8)();
extern Handler_D69D8 g_00844810[];

extern "C"
extern "C" void sub_D6A08(Dispatch_D69D8 *object)
{
    Handler_D69D8 handler = g_00844810[object->state];
    (object->*handler)();
}
