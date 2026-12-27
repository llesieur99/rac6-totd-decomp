/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_15D080`
 * Address  : 0x0015D080 (disc)
 * Extent   : 0x0015D080 .. 0x0015D100 (128 bytes, 32 instructions)
 * Global   : `g_00847128`, at 0x00847128 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008929F4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct StateDispatch {
    char pad[56];
    int state;
};

typedef void (StateDispatch::*Handler)();
extern Handler g_00847128[];

extern "C"
void sub_15D080(StateDispatch *object)
{
    Handler handler = g_00847128[object->state];
    (object->*handler)();
}
