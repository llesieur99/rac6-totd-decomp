/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_156F90`
 * Address  : 0x00156F90 (disc)
 * Extent   : 0x00156F90 .. 0x00157010 (128 bytes, 32 instructions)
 * Global   : `g_00846FC0`, at 0x00846FC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892888 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct StateDispatch {
    char pad[20];
    int state;
};

typedef void (StateDispatch::*Handler)();
extern Handler g_00846FC0[];

extern "C"
void sub_156F90(StateDispatch *object)
{
    Handler handler = g_00846FC0[object->state];
    (object->*handler)();
}
