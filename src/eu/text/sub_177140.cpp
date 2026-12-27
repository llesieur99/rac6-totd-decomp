/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_177140`
 * Address  : 0x00177140 (disc)
 * Extent   : 0x00177140 .. 0x001771C4 (132 bytes, 33 instructions)
 * Global   : `g_008476F0`, at 0x008476F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892FE0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct Dispatch177140 {
    char pad[160];
    int state;
};

typedef void (Dispatch177140::*Handler)(int);
extern Handler g_008476F0[];

extern "C"
void sub_177140(Dispatch177140 *object)
{
    Handler handler = g_008476F0[object->state];
    (object->*handler)(1);
}
