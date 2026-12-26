/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5F7E8`
 * Address  : 0x0005F7E8 (disc)
 * Extent   : 0x0005F7E8 .. 0x0005F980 (408 bytes, 102 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_5F698`, at 0x0005F698 (disc)
 * Callee   : `sub_11720`, at 0x00011720 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A5B8, 0x0088A5C0, 0x0088A5D4, 0x0088A5D8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "vec4.h"

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad4[2076];
    unsigned int keys[48];
    Vec4 slots[48];
    unsigned short count;
    unsigned short done;
};

extern "C" {
extern char g_10731DA0[];
extern void sub_11720(Object *);
extern unsigned char sub_14000(char *, float *, float);
extern void sub_103E0(unsigned int *, int);
extern void sub_5F698(Object *, Vec4, float) __attribute__((visibility("hidden")));
}

extern "C"
void sub_5F7E8(Object *self)
{
    if (self->done == 0)
        sub_11720(self);
    for (int i = 0; i < 48; ++i) {
        if (self->slots[i].w != -1.0f) {
            if (sub_14000(g_10731DA0, &self->slots[i].w, 1.0f)) {
                self->slots[i].w = -1.0f;
                sub_103E0(&self->keys[i], 0);
                self->count--;
            } else {
                sub_5F698(self, self->slots[i], 0.3f);
            }
        }
    }
    if (self->count == 0 && self->done != 0)
        self->v6();
}
