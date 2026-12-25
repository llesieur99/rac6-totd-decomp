/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_44390`
 * Address  : 0x00044390 (disc)
 * Extent   : 0x00044390 .. 0x00044454 (196 bytes, 49 instructions)
 * Callee   : `sub_441F8`, at 0x000441F8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */

typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec;

struct Moby {
    char pad_0[0x30];
    Vec pos;
};

struct Obj {
    char pad_0[0x14];
    struct Moby *moby;
    char pad_18[0x368];
    Vec f_380;
    char pad_390[0x94];
    unsigned int f_424[2];
    char pad_42c[0xAC];
    unsigned short f_4d8;
};

extern "C" bool sub_441F8(unsigned int, Vec, Vec) __attribute__((visibility("hidden")));
extern "C" void sub_44390(struct Obj *);

void sub_44390(struct Obj *p)
{
    int i;
    if (p->f_4d8 & 0x800)
        return;
    if (p->f_4d8 & 0x400) {
        for (i = 0; i < 2; i++) {
            if (sub_441F8(p->f_424[i], p->moby->pos, p->f_380))
                p->f_424[i] = 0;
        }
        p->f_380 = p->moby->pos;
    }
}
