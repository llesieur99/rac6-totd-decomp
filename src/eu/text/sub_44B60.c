/*
 * Target   : EU (BCES00052)
 * Address  : 0x00044B60 (disc)
 * Extent   : 0x00044B60 .. 0x00044BD8 (120 bytes, 30 instructions)
 * Callee   : `sub_126F0`, at 0x000126F0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A060 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Obj {
    char pad_0[0x48C];
    int index;
    char pad_490[0x34];
    float f_4c4;
};

extern unsigned int g_10723AC4;
extern char *g_10723AC8;
extern _Bool sub_126F0(void *, float);

int sub_44B60(struct Obj *p)
{
    _Bool r = 0;
    int i = p->index;
    _Bool ok = i >= 0 && i < (int)g_10723AC4;
    if (ok) {
        char *e = g_10723AC8 + (i << 4);
        if (e)
            r = sub_126F0(e, p->f_4c4);
    }
    return r;
}
