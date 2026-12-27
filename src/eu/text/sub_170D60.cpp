/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_170D60`
 * Address  : 0x00170D60 (disc)
 * Extent   : 0x00170D60 .. 0x00170DE0 (128 bytes, 32 instructions)
 * Global   : `g_00847538`, at 0x00847538 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892E34 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct Dispatch170D60 {
    char pad[20];
    int state;
};

typedef void (Dispatch170D60::*Handler)();
extern Handler g_00847538[];

extern "C"
void sub_170D60(Dispatch170D60 *object)
{
    Handler handler = g_00847538[object->state];
    (object->*handler)();
}
