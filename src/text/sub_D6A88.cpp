/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D6A88`
 * Address  : 0x000D6A88 (disc)
 * Extent   : 0x000D6A88 .. 0x000D6B68 (224 bytes, 56 instructions)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_00844800`, at 0x00844800 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008906F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D6A88.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Dispatch_D6A58 {
    char pad[20];
    void *owner;
    char gap[72];
    int state;
};

typedef void (Dispatch_D6A58::*Handler_D6A58)();
extern Handler_D6A58 g_00844800[];

extern "C" void sub_13960(void *);

extern "C"
extern "C" void sub_D6A88(Dispatch_D6A58 *object)
{
    if ((unsigned)object->state < 2) {
        Handler_D6A58 handler = g_00844800[object->state];
        (object->*handler)();
    }
    sub_13960(object->owner);
}
