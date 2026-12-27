/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_154E20`
 * Address  : 0x00154E20 (disc)
 * Extent   : 0x00154E20 .. 0x00154ECC (172 bytes, 43 instructions)
 * Callee   : `sub_154970`, at 0x00154970 (disc)
 * Callee   : `sub_154880`, at 0x00154880 (disc)
 * Callee   : `sub_154B30`, at 0x00154B30 (disc)
 * Global   : `g_00846F38`, at 0x00846F38 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892830 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 */

struct StateDispatch {
    char pad[20];
    int state;
};

typedef void (StateDispatch::*Handler)();
extern Handler g_00846F38[];

extern "C" __attribute__((visibility("hidden"))) void sub_154970(StateDispatch *);
extern "C" __attribute__((visibility("hidden"))) void sub_154880(StateDispatch *);
extern "C" __attribute__((visibility("hidden"))) void sub_154B30(StateDispatch *);

extern "C"
void sub_154E20(StateDispatch *object)
{
    sub_154970(object);
    sub_154880(object);
    sub_154B30(object);
    Handler handler = g_00846F38[object->state];
    (object->*handler)();
}
