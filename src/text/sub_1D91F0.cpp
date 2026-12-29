/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D91F0`
 * Address  : 0x001D91F0 (disc)
 * Extent   : 0x001D91F0 .. 0x001D9270 (128 bytes, 32 instructions)
 * Global   : `g_00849E80`, at 0x00849E80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008951E4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct Dispatch1D91C0 {
    char pad[32];
    int state;
};

typedef void (Dispatch1D91C0::*Handler)();
extern Handler g_00849E80[];

extern "C"
void sub_1D91F0(Dispatch1D91C0 *object)
{
    Handler handler = g_00849E80[object->state];
    (object->*handler)();
}
