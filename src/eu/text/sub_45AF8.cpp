/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_45AF8`
 * Address  : 0x00045AF8 (disc)
 * Extent   : 0x00045AF8 .. 0x00045C20 (296 bytes, 74 instructions)
 * Callee   : `sub_44F98`, at 0x00044F98 (disc)
 * Callee   : `sub_C6E08`, at 0x000C6E08 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A03C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Entry;

struct Obj {
    char pad_0[20];
    Entry *moby;
    char pad_18[0x318];
    Vec velocity;
    char pad_340[0x164];
    int state;
    char pad_4a8[0x30];
    unsigned short flags;
};

extern "C" {
void sub_44F98(Obj *, int) __attribute__((visibility("hidden")));
void sub_C6E08(Vec *, Entry *);
void sub_45AF8(Obj *);
}

static inline bool is_rising(const Vec &v)
{
    return v.y > 0.0f;
}

void sub_45AF8(Obj *p)
{
    Vec &velocity = p->velocity;
    int rising = is_rising(velocity);
    if (p->state != 36 && p->state != 11 && p->state != 12 && p->state != 34
        && (p->flags & 0x1000) && rising && !(p->flags & 0x4000))
        sub_44F98(p, 36);
    if ((p->flags & 0x4000) && !rising)
        p->flags &= ~0x4000;
    sub_C6E08(&velocity, p->moby);
}
