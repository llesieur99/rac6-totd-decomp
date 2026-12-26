/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_79D20`
 * Address  : 0x00079D20 (disc)
 * Extent   : 0x00079D20 .. 0x00079D74 (84 bytes, 21 instructions)
 * Callee   : `sub_79B90`, at 0x00079B90 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AFFC, 0x0088B000 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Places the object through `sub_79B90` and sets one float of each side.
 */

struct Settings {
    char pad_0000[0x1380];
    float f_1380;
};

struct Source {
    char pad_0000[0x213c];
    Settings *f_213c;
};

struct Object {
    char pad_00[0x60];
    float f_60;
};

extern "C" void sub_79B90(unsigned long long, unsigned long long) __attribute__((visibility("hidden")));
extern "C" void sub_79D20(Object *p0, Source *p1);

void sub_79D20(Object *p0, Source *p1)
{
    sub_79B90((unsigned int)p0, (unsigned int)p1);
    p1->f_213c->f_1380 = 0.01f;
    p0->f_60 = 100.0f;
}
