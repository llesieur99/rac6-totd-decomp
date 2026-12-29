/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Unless the object's target belongs to the group, hands control over when
 * the target's distance crosses the object's range (with a margin of 1.21
 * on the way out).  The two group words are declared const: with a plain
 * `int` the two register saves of the prologue come out in the other order.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_61C00`
 * Address  : 0x00061C00 (disc)
 * Extent   : 0x00061C00 .. 0x00061D78 (376 bytes, 94 instructions)
 * Callee   : `sub_12B30`, at 0x00012B30 (disc)
 * Callee   : `sub_120E0`, at 0x000120E0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_100292C4`, at 0x100292C4 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A680, 0x0088A684, 0x0088A688, 0x0088A68C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_61C00.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Position { float x, y, z, w; } __attribute__((aligned(16)));
struct Target {
    char pad_0[0x30];
    Position position;
    char pad_40[0x88];
    void *f_c8;
};
struct Settings {
    char pad_0[0xd0];
    int f_d0;
};

struct Object {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void leave();
    virtual void enter();
    char pad_4[0x10];
    Target *target;
    char pad_18[0x110];
    float range;
    int state;
};

extern "C" int sub_12B30(unsigned long long);
extern "C" float sub_120E0(Position, int);
extern "C" void sub_13960(Target *);
extern const int g_100292C4;
extern const int g_100292B4;
extern Settings g_10731D00;
extern "C" void sub_61C00(Object *);

static inline bool is_group(Object *self, int group)
{
    void *p = self->target->f_c8;
    if (p)
        return sub_12B30((unsigned int)p) == group;
    return group == g_100292B4;
}

extern "C" void sub_61C00(Object *self)
{
    if (!is_group(self, g_100292C4)) {
        float distance = sub_120E0(self->target->position, 0);
        if (self->range * 1.21f < distance && self->state != 0) {
            self->enter();
            self->state = 0;
        } else if (distance < self->range && self->state == 0) {
            self->leave();
            self->state = g_10731D00.f_d0;
            sub_13960(self->target);
        }
    }
}
