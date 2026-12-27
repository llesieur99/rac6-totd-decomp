/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_177A70`
 * Address  : 0x00177A70 (disc)
 * Extent   : 0x00177A70 .. 0x00177AF0 (128 bytes, 32 instructions)
 * Global   : `g_00847760`, at 0x00847760 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893008 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct Dispatch177A70 {
    char pad[20];
    int state;
};

typedef void (Dispatch177A70::*Handler)();
extern Handler g_00847760[];

extern "C"
void sub_177A70(Dispatch177A70 *object)
{
    Handler handler = g_00847760[object->state];
    (object->*handler)();
}
