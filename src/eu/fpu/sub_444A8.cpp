/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_444A8`
 * Address  : 0x000444A8 (disc)
 * Extent   : 0x000444A8 .. 0x000445A0 (248 bytes, 62 instructions)
 * Callee   : `sub_3A3A8`, at 0x0003A3A8 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A008, 0x0088A020, 0x0088A040 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "../text/react_0017.h"
#include "FPU.h"

struct Obj {
    char pad_0[0x360];
    unsigned int handle;
    char pad_364[0x1C];
    Vec4 f_380;
    Vec4 f_390;
    char pad_3a0[0x12C];
    float f_4cc;
    char pad_4d0[4];
    float f_4d4;
    unsigned short f_4d8;
};

static inline void set_both(Vec4 &a, Vec4 &b, const Vec4 &v)
{
    a = v;
    b = v;
}
static inline void set_val(Vec4 &a, Vec4 &b, Vec4 v)
{
    a = v;
    b = v;
}

static inline float planar(const Vec4 &a, const Vec4 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return ppu_sqrt(dx * dx + dy * dy);
}

extern "C" unsigned int sub_3A3A8(void);
extern "C" void sub_444A8(Obj *);

void sub_444A8(Obj *p)
{
    p->handle = sub_3A3A8();
    Node *node = lookup(p->handle);
    if (node) {
        p->f_4d4 = 0.3f;
        p->f_4d8 |= 8;
        Vec4 v = node->position;
        p->f_380 = v;
        p->f_390 = v;
        p->f_4cc = planar(p->f_380, p->f_390) / 10.0f;
    }
}
