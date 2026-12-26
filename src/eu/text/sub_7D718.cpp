/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7D718`
 * Address  : 0x0007D718 (disc)
 * Extent   : 0x0007D718 .. 0x0007D7EC (212 bytes, 53 instructions)
 * Callee   : `sub_7C310`, at 0x0007C310 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B1B8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Takes over a description into the object, once.
 */

struct Rows { __vector float row0, row1, row2, row3; };
struct State {
    int active;
    float time;
    bool fresh;
};
struct Source {
    char pad_0[0x20];
    int f_20;
    char pad_24[4];
    int f_28;
    int f_2c;
    unsigned kind;
    int f_34;
    int f_38;
    char pad_3c[4];
    Rows rows;
};
struct Object {
    char pad_0[0x58];
    State state;
    char pad_64[0];
    int f_64;
    int f_68;
    int f_6c;
    char pad_70[0x68];
    int f_d8;
    unsigned f_dc;
    int f_e0;
    char pad_e4[0x4c];
    Rows rows;
};
struct Settings {
    char pad_0[0xb4];
    float f_b4;
};

extern "C" __attribute__((visibility("hidden"))) void sub_7C310(unsigned long long, unsigned long long);
extern Settings g_10731D00;
extern "C" void sub_7D718(Object *, Source *);

void sub_7D718(Object *p0, Source *p1)
{
    State *state = &p0->state;
    if (state->active)
        return;
    p0->f_64 = p1->f_20;
    p0->f_68 = p1->f_28;
    p0->f_6c = p1->f_2c;
    p0->rows = p1->rows;
    p0->f_d8 = p1->f_38;
    p0->f_dc = p1->kind;
    p0->f_e0 = p1->f_34;
    sub_7C310((unsigned)p0, p0->f_dc);
    state->active = 1;
    state->fresh = true;
    state->time = g_10731D00.f_b4;
}
